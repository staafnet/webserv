#ifndef SERVERCONFIG_HPP
#define SERVERCONFIG_HPP

#include <string>
#include <vector>
#include <map>
#include "LocationConfig.hpp"

class ServerConfig {
private:
	std::string _host;
	int _port;
	std::string _serverName;
	std::map<int, std::string> _errorPages;
	size_t _clientMaxBodySize;
	std::vector<LocationConfig> _locations;
public:
	ServerConfig();
	void setPort(int port);
	void setServerName(const std::string& name);
	void setErrorPage(int code, const std::string& path);
	void setClientMaxBodySize(size_t size);
	void addLocation(const LocationConfig& location);
	const std::string& getHost() const;
	int getPort() const;
	const std::string& getServerName() const;
	std::string getErrorPage(int code) const;
	size_t getClientMaxBodySize() const;
	const std::vector<LocationConfig>& getLocations() const;
	const LocationConfig* findLocation(const std::string& path) const;
};

#endif
