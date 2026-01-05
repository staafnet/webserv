#include "Response.hpp"
#include "Utils.hpp"
#include <sstream>

Response::Response() : _statusCode(200), _statusMessage("OK") {
	setHeader("Server", "webserv/1.0");
	setHeader("Date", Utils::getCurrentTime());
}

Response::Response(int statusCode) : _statusCode(statusCode) {
	_statusMessage = getStatusMessage(statusCode);
	setHeader("Server", "webserv/1.0");
	setHeader("Date", Utils::getCurrentTime());
}

void Response::setHeader(const std::string& key, const std::string& value) {
	_headers[key] = value;
}

void Response::setBody(const std::string& body) {
	_body = body;
	setHeader("Content-Length", Utils::intToString(body.length()));
}

std::string Response::build() const {
	std::ostringstream response;
	response << "HTTP/1.1 " << _statusCode << " " << _statusMessage << "\r\n";
	for (std::map<std::string, std::string>::const_iterator it = _headers.begin();
		 it != _headers.end(); ++it) {
		response << it->first << ": " << it->second << "\r\n";
	}
	response << "\r\n";
	response << _body;
	return response.str();
}

std::string Response::getStatusMessage(int code) const {
	switch (code) {
		case 200: return "OK";
		case 201: return "Created";
		case 204: return "No Content";
		case 301: return "Moved Permanently";
		case 302: return "Found";
		case 400: return "Bad Request";
		case 403: return "Forbidden";
		case 404: return "Not Found";
		case 405: return "Method Not Allowed";
		case 413: return "Request Entity Too Large";
		case 500: return "Internal Server Error";
		case 501: return "Not Implemented";
		case 505: return "HTTP Version Not Supported";
		default: return "Unknown";
	}
}

void Response::buildErrorPage(int code) {
	_statusCode = code;
	_statusMessage = getStatusMessage(code);
	std::ostringstream body;
	body << "<!DOCTYPE html>\n"
		 << "<html>\n"
		 << "<head><title>" << code << " " << _statusMessage << "</title></head>\n"
		 << "<body>\n"
		 << "<h1>" << code << " " << _statusMessage << "</h1>\n"
		 << "<hr>\n"
		 << "<p>webserv/1.0</p>\n"
		 << "</body>\n"
		 << "</html>\n";
	setBody(body.str());
	setHeader("Content-Type", "text/html");
}

void Response::buildRedirect(const std::string& location) {
	_statusCode = 301;
	_statusMessage = getStatusMessage(301);
	setHeader("Location", location);
	setBody("");
}
