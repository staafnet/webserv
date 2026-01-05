#include "ConfigParser.hpp"
#include "Utils.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

void ConfigParser::parseConfig(const std::string& configFile, std::vector<ServerConfig>& servers) {
	std::ifstream file(configFile.c_str());
	if (!file.is_open())
		throw std::runtime_error("Could not open config file: " + configFile);
	std::stringstream buffer;
	buffer << file.rdbuf();
	std::string content = buffer.str();
	ConfigParser parser;
	parser._currentToken = 0;
	parser.tokenize(content);
	while (parser._currentToken < parser._tokens.size()) {
		std::string token = parser.peekToken();
		if (token == "server")
			parser.parseServerBlock(servers);
		else
			throw std::runtime_error("Unexpected token in config: " + token);
	}
}

void ConfigParser::tokenize(const std::string& content) {
	std::string token;
	bool inComment = false;
	for (size_t i = 0; i < content.length(); i++) {
		char c = content[i];
		if (c == '#') {
			inComment = true;
			continue;
		}
		if (c == '\n') {
			inComment = false;
			if (!token.empty()) {
				_tokens.push_back(token);
				token.clear();
			}
			continue;
		}
		if (inComment)
			continue;
		if (c == '{' || c == '}' || c == ';') {
			if (!token.empty()) {
				_tokens.push_back(token);
				token.clear();
			}
			_tokens.push_back(std::string(1, c));
		} else if (std::isspace(c)) {
			if (!token.empty()) {
				_tokens.push_back(token);
				token.clear();
			}
		} else {
			token += c;
		}
	}
	if (!token.empty())
		_tokens.push_back(token);
}

void ConfigParser::parseServerBlock(std::vector<ServerConfig>& servers) {
	expect("server");
	expect("{");
	ServerConfig serverConfig;
	while (_currentToken < _tokens.size() && peekToken() != "}") {
		std::string directive = getNextToken();
		if (directive == "listen") {
			std::string portStr = getNextToken();
			serverConfig.setPort(Utils::stringToInt(portStr));
			expect(";");
		}
		else if (directive == "server_name") {
			std::string name = getNextToken();
			serverConfig.setServerName(name);
			expect(";");
		}
		else if (directive == "client_max_body_size") {
			std::string sizeStr = getNextToken();
			size_t size = Utils::stringToInt(sizeStr);
			std::string lowerSize = Utils::toLower(sizeStr);
			if (lowerSize.find("m") != std::string::npos)
				size *= 1024 * 1024;
			else if (lowerSize.find("k") != std::string::npos)
				size *= 1024;
			serverConfig.setClientMaxBodySize(size);
			expect(";");
		}
		else if (directive == "error_page") {
			std::string codeStr = getNextToken();
			int code = Utils::stringToInt(codeStr);
			std::string path = getNextToken();
			serverConfig.setErrorPage(code, path);
			expect(";");
		}
		else if (directive == "location") {
			parseLocationBlock(serverConfig);
		}
		else {
			throw std::runtime_error("Unknown server directive: " + directive);
		}
	}
	expect("}");
	servers.push_back(serverConfig);
}

void ConfigParser::parseLocationBlock(ServerConfig& serverConfig) {
	std::string path = getNextToken();
	expect("{");
	LocationConfig locationConfig(path);
	while (_currentToken < _tokens.size() && peekToken() != "}") {
		std::string directive = getNextToken();
		if (directive == "root") {
			std::string root = getNextToken();
			locationConfig.setRoot(root);
			expect(";");
		}
		else if (directive == "index") {
			while (peekToken() != ";") {
				locationConfig.addIndex(getNextToken());
			}
			expect(";");
		}
		else if (directive == "allowed_methods") {
			while (peekToken() != ";") {
				locationConfig.addAllowedMethod(getNextToken());
			}
			expect(";");
		}
		else if (directive == "autoindex") {
			std::string value = getNextToken();
			locationConfig.setAutoindex(value == "on");
			expect(";");
		}
		else if (directive == "upload_enable") {
			std::string value = getNextToken();
			locationConfig.setUploadEnable(value == "on");
			expect(";");
		}
		else if (directive == "upload_path") {
			std::string path = getNextToken();
			locationConfig.setUploadPath(path);
			expect(";");
		}
		else if (directive == "cgi_extension") {
			std::string ext = getNextToken();
			std::string path = getNextToken();
			locationConfig.addCgiExtension(ext, path);
			expect(";");
		}
		else if (directive == "return") {
			getNextToken();
			std::string redirect = getNextToken();
			locationConfig.setRedirect(redirect);
			expect(";");
		}
		else {
			throw std::runtime_error("Unknown location directive: " + directive);
		}
	}
	expect("}");
	serverConfig.addLocation(locationConfig);
}

std::string ConfigParser::getNextToken() {
	if (_currentToken >= _tokens.size())
		throw std::runtime_error("Unexpected end of config file");
	return _tokens[_currentToken++];
}

std::string ConfigParser::peekToken() {
	if (_currentToken >= _tokens.size())
		throw std::runtime_error("Unexpected end of config file");
	return _tokens[_currentToken];
}

void ConfigParser::expect(const std::string& token) {
	std::string next = getNextToken();
	if (next != token)
		throw std::runtime_error("Expected '" + token + "' but got '" + next + "'");
}