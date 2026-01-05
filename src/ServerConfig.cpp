#include "ServerConfig.hpp"

ServerConfig::ServerConfig() : _host("0.0.0.0"), _port(8080), _clientMaxBodySize(1048576) {}

void ServerConfig::setPort(int port) { _port = port; }

void ServerConfig::setServerName(const std::string& name) { _serverName = name; }

void ServerConfig::setErrorPage(int code, const std::string& path) { _errorPages[code] = path; }

void ServerConfig::setClientMaxBodySize(size_t size) { _clientMaxBodySize = size; }

void ServerConfig::addLocation(const LocationConfig& location) { _locations.push_back(location); }

const std::string& ServerConfig::getHost() const { return _host; }

int ServerConfig::getPort() const { return _port; }

const std::string& ServerConfig::getServerName() const { return _serverName; }

std::string ServerConfig::getErrorPage(int code) const {
	std::map<int, std::string>::const_iterator it = _errorPages.find(code);
	if (it != _errorPages.end())
		return it->second;
	return "";
}

size_t ServerConfig::getClientMaxBodySize() const { return _clientMaxBodySize; }

const std::vector<LocationConfig>& ServerConfig::getLocations() const { return _locations; }

const LocationConfig* ServerConfig::findLocation(const std::string& path) const {
	size_t bestMatchLen = 0;
	const LocationConfig* bestMatch = NULL;
	for (size_t i = 0; i < _locations.size(); i++) {
		const std::string& locPath = _locations[i].getPath();
		if (path.find(locPath) == 0) {
			if (locPath.length() > bestMatchLen) {
				bestMatchLen = locPath.length();
				bestMatch = &_locations[i];
			}
		}
	}
	return bestMatch;
}
