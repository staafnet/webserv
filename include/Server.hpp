#ifndef SERVER_HPP
#define SERVER_HPP

#include <vector>
#include <map>
#include <string>
#include <sys/select.h>
#include "ServerConfig.hpp"
#include "Socket.hpp"
#include "Client.hpp"
#include "Session.hpp"

class Server {
private:
	std::vector<ServerConfig> _servers;
	std::vector<Socket> _sockets;
	std::map<int, Client> _clients;
	fd_set _readFds;
	fd_set _writeFds;
	int _maxFd;
	SessionManager _sessionManager;
	void handleClientRequest(int fd);
	void handleClientResponse(int fd);
	void closeClient(int fd);
public:
	Server(const std::string& configFile);
	~Server();
	void run();
	SessionManager& getSessionManager();
};

#endif
