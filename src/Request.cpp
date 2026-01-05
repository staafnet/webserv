#include "Request.hpp"
#include "Utils.hpp"
#include <sstream>

Request::Request() : _complete(false) {}

bool Request::parse(const std::string& rawRequest) {
	size_t headerEnd = rawRequest.find("\r\n\r\n");
	if (headerEnd == std::string::npos)
		return false;
	std::string headerSection = rawRequest.substr(0, headerEnd);
	std::string bodySection = rawRequest.substr(headerEnd + 4);
	std::istringstream stream(headerSection);
	std::string line;
	if (std::getline(stream, line)) {
		if (line[line.length() - 1] == '\r')
			line = line.substr(0, line.length() - 1);
		parseRequestLine(line);
	}
	while (std::getline(stream, line)) {
		if (line[line.length() - 1] == '\r')
			line = line.substr(0, line.length() - 1);
		if (line.empty())
			break;
		size_t colon = line.find(':');
		if (colon != std::string::npos) {
			std::string key = line.substr(0, colon);
			std::string value = line.substr(colon + 1);
			value = Utils::trim(value);
			_headers[key] = value;
		}
	}
	std::string transferEncoding = getHeader("Transfer-Encoding");
	if (Utils::toLower(transferEncoding).find("chunked") != std::string::npos) {
		_body = dechunkBody(bodySection);
	} else {
		_body = bodySection;
	}
	_complete = true;
	return true;
}

void Request::parseRequestLine(const std::string& line) {
	std::istringstream stream(line);
	stream >> _method >> _uri >> _httpVersion;
	size_t queryPos = _uri.find('?');
	if (queryPos != std::string::npos) {
		_queryString = _uri.substr(queryPos + 1);
		_uri = _uri.substr(0, queryPos);
	}
}

const std::string& Request::getMethod() const { return _method; }

const std::string& Request::getUri() const { return _uri; }

const std::string& Request::getHttpVersion() const { return _httpVersion; }

std::string Request::getHeader(const std::string& key) const {
	std::map<std::string, std::string>::const_iterator it = _headers.find(key);
	if (it != _headers.end())
		return it->second;
	return "";
}

const std::string& Request::getBody() const { return _body; }

const std::string& Request::getQueryString() const { return _queryString; }

void Request::clear() {
	_method.clear();
	_uri.clear();
	_httpVersion.clear();
	_headers.clear();
	_body.clear();
	_queryString.clear();
	_complete = false;
}

std::string Request::dechunkBody(const std::string& chunkedBody) {
	std::string result;
	size_t pos = 0;
	while (pos < chunkedBody.length()) {
		size_t lineEnd = chunkedBody.find("\r\n", pos);
		if (lineEnd == std::string::npos)
			break;
		std::string sizeStr = chunkedBody.substr(pos, lineEnd - pos);
		size_t chunkSize = 0;
		std::istringstream(sizeStr) >> std::hex >> chunkSize;
		if (chunkSize == 0)
			break;
		pos = lineEnd + 2;
		if (pos + chunkSize <= chunkedBody.length()) {
			result.append(chunkedBody.substr(pos, chunkSize));
			pos += chunkSize + 2;
		} else {
			break;
		}
	}
	return result;
}
