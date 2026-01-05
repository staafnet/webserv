#ifndef CGI_HPP
#define CGI_HPP

#include <string>
#include <map>
#include "Request.hpp"

class CGI {
private:
	std::string _scriptPath;
	std::string _cgiPath;
	std::map<std::string, std::string> _env;
	void setupEnvironment(const Request& request);
public:
	CGI(const std::string& scriptPath, const std::string& cgiPath);
	std::string execute(const Request& request);
};

#endif
