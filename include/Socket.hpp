#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <string>
#include <sys/socket.h>
#include <netinet/in.h>

class Socket {
private:
	int _fd;
	std::string _host;
	int _port;
	struct sockaddr_in _address;
public:
	Socket(const std::string& host, int port);
	Socket(const Socket& other);
	~Socket();
	void create();
	void bind();
	void listen(int backlog = 128);
	int accept(std::string& clientIp, int& clientPort);
	int getFd() const;
};

#endif
