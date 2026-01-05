#ifndef CONFIGPARSER_HPP
#define CONFIGPARSER_HPP

#include <string>
#include <vector>
#include <fstream>
#include "ServerConfig.hpp"
#include "LocationConfig.hpp"

class ConfigParser {
private:
	std::vector<std::string> _tokens;
	size_t _currentToken;
	std::string getNextToken();
	std::string peekToken();
	void tokenize(const std::string& content);
	void parseServerBlock(std::vector<ServerConfig>& servers);
	void parseLocationBlock(ServerConfig& serverConfig);
	void expect(const std::string& token);
public:
	static void parseConfig(const std::string& configFile, std::vector<ServerConfig>& servers);
};

#endif
