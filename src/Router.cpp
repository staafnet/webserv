#include "Router.hpp"
#include "Utils.hpp"
#include "CGI.hpp"
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <fstream>
#include <sstream>

Router::Router(const ServerConfig& config, SessionManager* sessionManager) 
	: _serverConfig(config), _sessionManager(sessionManager) {}

Router::~Router() {}

static std::string buildPath(const LocationConfig& loc, const std::string& uri) { 
	std::string path = loc.getRoot();
	if (!path.empty() && path[path.length() - 1] != '/') path += "/"; 
	std::string uriSuffix = uri.substr(loc.getPath().length());
	if (!uriSuffix.empty() && uriSuffix[0] == '/') uriSuffix = uriSuffix.substr(1);
	if (uriSuffix.empty()) {
		std::string locPath = loc.getPath();
		if (!locPath.empty() && locPath[0] == '/') locPath = locPath.substr(1);
		path += locPath;
	} else {
		std::string locPath = loc.getPath();
		if (!locPath.empty() && locPath[0] == '/') locPath = locPath.substr(1);
		if (!locPath.empty()) path += locPath + "/";
		path += uriSuffix;
	}
	return path;
}

Response Router::serveErrorPage(int code) { 
	std::string errorPagePath = _serverConfig.getErrorPage(code); 
	if (!errorPagePath.empty()) {
		std::ifstream file(errorPagePath.c_str(), std::ios::binary);
		if (file.is_open()) { 
			std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
			Response r(code);
			r.setBody(content);
			r.setHeader("Content-Type", "text/html");
			return r;
		}
	}
	Response r(code);
	r.buildErrorPage(code);
	return r;
}

Response Router::route(const Request& request) {
	std::string sessionId;
	if (_sessionManager) {
		sessionId = getCookie(request, "session_id");
		Session* session = NULL;
		if (!sessionId.empty())
			session = _sessionManager->getSession(sessionId);
		if (!session) {
			session = &_sessionManager->createSession();
			sessionId = session->getId();
		}
	}
	const LocationConfig* location = _serverConfig.findLocation(request.getUri());
	if (!location) {
		Response resp = serveErrorPage(404);
		if (_sessionManager && !sessionId.empty())
			resp.setHeader("Set-Cookie", "session_id=" + sessionId + "; Path=/");
		return resp;
	}
	if (!location->getRedirect().empty()) {
		Response response;
		response.buildRedirect(location->getRedirect());
		if (_sessionManager && !sessionId.empty())
			response.setHeader("Set-Cookie", "session_id=" + sessionId + "; Path=/");
		return response;
	}
	if (!location->isMethodAllowed(request.getMethod())) {
		Response resp = serveErrorPage(405);
		if (_sessionManager && !sessionId.empty())
			resp.setHeader("Set-Cookie", "session_id=" + sessionId + "; Path=/");
		return resp;
	}
	Response response;
	if (request.getMethod() == "GET")
		response = handleGet(request, *location);
	else if (request.getMethod() == "POST")
		response = handlePost(request, *location);
	else if (request.getMethod() == "DELETE")
		response = handleDelete(request, *location);
	else
		response = serveErrorPage(501);
	if (_sessionManager && !sessionId.empty())
		response.setHeader("Set-Cookie", "session_id=" + sessionId + "; Path=/");
	return response;
}

Response Router::handleGet(const Request& request, const LocationConfig& location) { 
	std::string path = buildPath(location, request.getUri()); 
	struct stat info;
	
	if (stat(path.c_str(), &info) == 0) {
		if (S_ISDIR(info.st_mode)) { 
			const std::vector<std::string>& indexes = location.getIndex(); 
			for (size_t i = 0; i < indexes.size(); i++) { 
				std::string indexPath = path + "/" + indexes[i];
				if (stat(indexPath.c_str(), &info) == 0 && S_ISREG(info.st_mode)) 
					return serveFile(indexPath); 
			}
			if (location.getAutoindex()) return serveDirectory(path, request.getUri()); 
			return serveErrorPage(403); 
		}
		size_t dotPos = path.find_last_of('.'); 
		if (dotPos != std::string::npos && !location.getCgiPath(path.substr(dotPos)).empty()) 
			return executeCgi(request, location); 
		return serveFile(path); 
	}
	std::string testPath = path;
	while (true) {
		size_t lastSlash = testPath.find_last_of('/');
		if (lastSlash == std::string::npos || lastSlash == 0)
			break;
		testPath = testPath.substr(0, lastSlash); 
		if (stat(testPath.c_str(), &info) == 0 && S_ISREG(info.st_mode)) {
			size_t dotPos = testPath.find_last_of('.');
			if (dotPos != std::string::npos && !location.getCgiPath(testPath.substr(dotPos)).empty())
				return executeCgi(request, location); 
			break;
		}
	}
	return serveFile(path); 
}

Response Router::handlePost(const Request& request, const LocationConfig& location) { 
	if (location.getUploadEnable()) return handleUpload(request, location); 
	std::string path = buildPath(location, request.getUri());
	size_t dotPos = path.find_last_of('.');
	if (dotPos != std::string::npos && !location.getCgiPath(path.substr(dotPos)).empty()) 
		return executeCgi(request, location); 
	return serveErrorPage(501);
}

Response Router::handleDelete(const Request& request, const LocationConfig& location) { 
	std::string path = buildPath(location, request.getUri());
	return unlink(path.c_str()) == 0 ? Response(204) : serveErrorPage(404); 
}

Response Router::serveFile(const std::string& path) { 
	std::ifstream file(path.c_str(), std::ios::binary);
	if (!file.is_open()) return serveErrorPage(404);
	std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>()); 
	Response response(200);
	response.setBody(content);
	response.setHeader("Content-Type", getContentType(path)); 
	return response;
}

Response Router::serveDirectory(const std::string& path, const std::string& uri) { 
	Response response(200);
	response.setBody(buildDirectoryListing(path, uri)); 
	response.setHeader("Content-Type", "text/html");
	return response;
}

Response Router::handleUpload(const Request& request, const LocationConfig& location) { 
	std::string filename = request.getUri().substr(request.getUri().find_last_of('/') + 1); 
	std::string filepath = location.getUploadPath() + "/" + filename;
	std::ofstream file(filepath.c_str(), std::ios::binary);
	if (!file.is_open()) return serveErrorPage(500);
	file << request.getBody(); 
	file.close();
	Response response(201);
	response.setBody("File uploaded successfully");
	response.setHeader("Content-Type", "text/plain");
	return response;
}

Response Router::executeCgi(const Request& request, const LocationConfig& location) { 
	std::string path = buildPath(location, request.getUri());
	std::string scriptPath = path;
	struct stat info;
	if (stat(scriptPath.c_str(), &info) != 0 || !S_ISREG(info.st_mode)) {
		while (true) {
			size_t lastSlash = scriptPath.find_last_of('/');
			if (lastSlash == std::string::npos || lastSlash == 0)
				break;
			scriptPath = scriptPath.substr(0, lastSlash);
			if (stat(scriptPath.c_str(), &info) == 0 && S_ISREG(info.st_mode))
				break; 
		}
	}
	size_t dotPos = scriptPath.find_last_of('.');
	std::string cgiPath = dotPos != std::string::npos ? location.getCgiPath(scriptPath.substr(dotPos)) : "";
	if (cgiPath.empty()) return serveErrorPage(500); 
	CGI cgi(scriptPath, cgiPath);
	std::string output = cgi.execute(request); 
	Response response(200);
	size_t headerEnd = output.find("\r\n\r\n");
	if (headerEnd == std::string::npos)
		headerEnd = output.find("\n\n"); 
	response.setBody(headerEnd != std::string::npos ? 
		output.substr(headerEnd + (output[headerEnd] == '\r' ? 4 : 2)) : output);
	response.setHeader("Content-Type", "text/html");
	return response;
}

std::string Router::buildDirectoryListing(const std::string& path, const std::string& uri) { 
	std::ostringstream html;
	html << "<!DOCTYPE html>\n<html>\n<head><title>Index of " << uri << "</title></head>\n";
	html << "<body>\n<h1>Index of " << uri << "</h1>\n<hr>\n<ul>\n";
	DIR* dir = opendir(path.c_str()); 
	if (dir) {
		struct dirent* entry;
		while ((entry = readdir(dir)) != NULL) { 
			std::string name = entry->d_name;
			if (name == ".") 
				continue;
			std::string href = uri;
			if (!Utils::endsWith(href, "/")) 
				href += "/";
			href += name; 
			html << "<li><a href=\"" << href << "\">" << name << "</a></li>\n"; 
		}
		closedir(dir);
	}
	html << "</ul>\n<hr>\n</body>\n</html>\n";
	return html.str();
}

std::string Router::getContentType(const std::string& filename) {
	size_t pos = filename.find_last_of('.');
	if (pos == std::string::npos) return "text/plain";
	std::string ext = filename.substr(pos);
	if (ext == ".html" || ext == ".htm") return "text/html"; 
	if (ext == ".css") return "text/css"; 
	if (ext == ".js") return "application/javascript"; 
	if (ext == ".json") return "application/json"; 
	if (ext == ".png") return "image/png"; 
	if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg"; 
	if (ext == ".gif") return "image/gif"; 
	return "text/plain"; 
}

std::string Router::getCookie(const Request& request, const std::string& name) {
	std::string cookieHeader = request.getHeader("Cookie");
	if (cookieHeader.empty()) return "";
	size_t pos = cookieHeader.find(name + "=");
	if (pos == std::string::npos) return "";
	pos += name.length() + 1;
	size_t end = cookieHeader.find(";", pos);
	if (end == std::string::npos)
		return cookieHeader.substr(pos);
	return cookieHeader.substr(pos, end - pos);
}
