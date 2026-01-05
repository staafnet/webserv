#ifndef ROUTER_HPP
#define ROUTER_HPP

#include <string>
#include "Request.hpp"
#include "Response.hpp"
#include "ServerConfig.hpp"
#include "LocationConfig.hpp"
#include "Session.hpp"

class Router {
private:
	const ServerConfig& _serverConfig;
	SessionManager* _sessionManager;
	Response handleGet(const Request& request, const LocationConfig& location);
	Response handlePost(const Request& request, const LocationConfig& location);
	Response handleDelete(const Request& request, const LocationConfig& location);
	Response serveFile(const std::string& path);
	Response serveDirectory(const std::string& path, const std::string& uri);
	Response handleUpload(const Request& request, const LocationConfig& location);
	Response executeCgi(const Request& request, const LocationConfig& location);
	Response serveErrorPage(int code);
	std::string buildDirectoryListing(const std::string& path, const std::string& uri);
	std::string getContentType(const std::string& filename);
	std::string getCookie(const Request& request, const std::string& name);
public:
	Router(const ServerConfig& config, SessionManager* sessionManager = NULL);
	~Router();
	Response route(const Request& request);
};

#endif
