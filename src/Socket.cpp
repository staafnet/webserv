#include "Socket.hpp"
#include <stdexcept>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <arpa/inet.h>

Socket::Socket(const std::string& host, int port) : _fd(-1), _host(host), _port(port) {
	std::memset(&_address, 0, sizeof(_address));
}

Socket::Socket(const Socket& other) : _fd(other._fd), _host(other._host), _port(other._port) {
	_address = other._address;
	const_cast<Socket&>(other)._fd = -1;
}

Socket::~Socket() {
	if (_fd >= 0)
		::close(_fd);
}

void Socket::create() {
	_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (_fd < 0)
		throw std::runtime_error("Failed to create socket");
	int opt = 1;
	if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
		throw std::runtime_error("Failed to set socket options");
	int flags = fcntl(_fd, F_GETFL, 0);
	if (flags < 0)
		throw std::runtime_error("Failed to get socket flags");
	if (fcntl(_fd, F_SETFL, flags | O_NONBLOCK) < 0)
		throw std::runtime_error("Failed to set non-blocking mode");
}

void Socket::bind() {
	_address.sin_family = AF_INET;
	_address.sin_port = htons(_port);
	if (_host == "0.0.0.0" || _host.empty())
		_address.sin_addr.s_addr = INADDR_ANY;
	else
		inet_pton(AF_INET, _host.c_str(), &_address.sin_addr);
	if (::bind(_fd, (struct sockaddr*)&_address, sizeof(_address)) < 0)
		throw std::runtime_error("Failed to bind socket to port");
}

void Socket::listen(int backlog) {
	if (::listen(_fd, backlog) < 0)
		throw std::runtime_error("Failed to listen on socket");
}

int Socket::accept(std::string& clientIp, int& clientPort) {
	struct sockaddr_in clientAddr;
	socklen_t clientLen = sizeof(clientAddr);
	int clientFd = ::accept(_fd, (struct sockaddr*)&clientAddr, &clientLen);
	if (clientFd < 0)
		return -1;
	char ipStr[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &clientAddr.sin_addr, ipStr, INET_ADDRSTRLEN);
	clientIp = ipStr;
	clientPort = ntohs(clientAddr.sin_port);
	int flags = fcntl(clientFd, F_GETFL, 0);
	if (flags >= 0)
		fcntl(clientFd, F_SETFL, flags | O_NONBLOCK);
	return clientFd;
}

int Socket::getFd() const { return _fd; }
