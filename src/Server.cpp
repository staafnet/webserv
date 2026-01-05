#include "Server.hpp"
#include "ConfigParser.hpp"
#include "Router.hpp"
#include <iostream>
#include <unistd.h>
#include <cstring>
#include <cstdlib>

Server::Server(const std::string& configFile) : _maxFd(0) {
	FD_ZERO(&_readFds); 
	FD_ZERO(&_writeFds); 
	ConfigParser::parseConfig(configFile, _servers); 
	for (size_t i = 0; i < _servers.size(); i++) { 
		Socket socket(_servers[i].getHost(), _servers[i].getPort()); 
		socket.create(); 
		socket.bind(); 
		socket.listen(); 
		_sockets.push_back(socket); 
	}
}

Server::~Server() { 
	for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it)
		close(it->first); 
}

void Server::run() { 
	while (true) { 
		FD_ZERO(&_readFds); 
		FD_ZERO(&_writeFds); 
		_maxFd = 0; 
		for (size_t i = 0; i < _sockets.size(); i++) { 
			int fd = _sockets[i].getFd();
			FD_SET(fd, &_readFds); 
			if (fd > _maxFd)
				_maxFd = fd;
		}
		for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) { 
			int fd = it->first;
			FD_SET(fd, &_readFds); 
			if (it->second.isResponseReady()) 
				FD_SET(fd, &_writeFds); 
			if (fd > _maxFd)
				_maxFd = fd;
		}
		struct timeval timeout; 
		timeout.tv_sec = 1; 
		timeout.tv_usec = 0;
		fd_set readFdsCopy = _readFds; 
		fd_set writeFdsCopy = _writeFds;
		int activity = select(_maxFd + 1, &readFdsCopy, &writeFdsCopy, NULL, &timeout); 
		if (activity < 0)
			continue;
		if (activity == 0) 
			continue;
		for (size_t i = 0; i < _sockets.size(); i++) { 
			int fd = _sockets[i].getFd();
			if (FD_ISSET(fd, &readFdsCopy)) { 
				std::string clientIp;
				int clientPort;
				int clientFd = _sockets[i].accept(clientIp, clientPort); 
				if (clientFd >= 0) { 
					Client client(clientFd, clientIp, clientPort); 
				_clients.insert(std::make_pair(clientFd, client)); 
				}
			}
		}
		std::vector<int> fdsToRead; 
		std::vector<int> fdsToWrite; 
		for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
			if (FD_ISSET(it->first, &readFdsCopy)) 
				fdsToRead.push_back(it->first);
			if (FD_ISSET(it->first, &writeFdsCopy)) 
				fdsToWrite.push_back(it->first);
		}
		for (size_t i = 0; i < fdsToRead.size(); i++) { 
			if (_clients.find(fdsToRead[i]) != _clients.end())
				handleClientRequest(fdsToRead[i]);
		}
		for (size_t i = 0; i < fdsToWrite.size(); i++) { 
			if (_clients.find(fdsToWrite[i]) != _clients.end())
				handleClientResponse(fdsToWrite[i]);
		}
		std::vector<int> timedOutClients; 
		for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
			if (it->second.isTimedOut(30)) 
				timedOutClients.push_back(it->first);
		}
		for (size_t i = 0; i < timedOutClients.size(); i++) { 
			closeClient(timedOutClients[i]);
		}
	}
}

void Server::handleClientRequest(int fd) {
	Client& client = _clients.find(fd)->second;
	ssize_t bytesRead = client.readData();
	if (bytesRead <= 0) {
		closeClient(fd);
		return;
	}
	client.processRequest();
	if (client.isRequestComplete()) {
		if (_servers.empty())
			return;
		std::string contentLengthStr = client.getRequest().getHeader("Content-Length");
		if (!contentLengthStr.empty()) {
			size_t contentLength = static_cast<size_t>(std::atol(contentLengthStr.c_str()));
			size_t maxBodySize = _servers[0].getClientMaxBodySize();
			if (contentLength > maxBodySize) {
				Response response(413);
				response.buildErrorPage(413);
				client.prepareResponse(response);
				return;
			}
		}
		Router router(_servers[0], &_sessionManager);
		Response response = router.route(client.getRequest());
		client.prepareResponse(response);
	}
}

void Server::handleClientResponse(int fd) {
	if (_clients.find(fd) == _clients.end())
		return;
	Client& client = _clients.find(fd)->second;
	if (!client.isResponseReady())
		return;
	ssize_t bytesWritten = client.writeData();
	if (bytesWritten >= 0 && client.getWriteBuffer().empty()) {
		closeClient(fd);
	}
}

void Server::closeClient(int fd) {
	close(fd);
	_clients.erase(fd);
}

SessionManager& Server::getSessionManager() {
	return _sessionManager;
}