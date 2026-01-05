#ifndef REQUEST_HPP
#define REQUEST_HPP

#include <string>
#include <map>

class Request {
private:
	std::string _method;
	std::string _uri;
	std::string _httpVersion;
	std::map<std::string, std::string> _headers;
	std::string _body;
	std::string _queryString;
	bool _complete;
public:
	Request();
	bool parse(const std::string& rawRequest);
	void parseRequestLine(const std::string& line);
	std::string dechunkBody(const std::string& chunkedBody);
	const std::string& getMethod() const;
	const std::string& getUri() const;
	const std::string& getHttpVersion() const;
	std::string getHeader(const std::string& key) const;
	const std::string& getBody() const;
	const std::string& getQueryString() const;
	void clear();
};

#endif
