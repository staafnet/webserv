#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include <string>
#include <map>

class Response {
private:
	int _statusCode;
	std::string _statusMessage;
	std::map<std::string, std::string> _headers;
	std::string _body;
	std::string getStatusMessage(int code) const;
public:
	Response();
	Response(int statusCode);
	void setHeader(const std::string& key, const std::string& value);
	void setBody(const std::string& body);
	std::string build() const;
	void buildErrorPage(int code);
	void buildRedirect(const std::string& location);
};

#endif
