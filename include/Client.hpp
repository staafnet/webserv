#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <sys/time.h>
#include <sys/types.h>
#include "Request.hpp"
#include "Response.hpp"

class Client {
private:
	int _fd;
	std::string _readBuffer;
	std::string _writeBuffer;
	Request _request;
	struct timeval _lastActivity;
	bool _requestComplete;
	bool _responseReady;
	std::string _clientIp;
	int _clientPort;
public:
	Client(int fd, const std::string& ip, int port);
	~Client();
	ssize_t readData();
	ssize_t writeData();
	void processRequest();
	void prepareResponse(const Response& response);
	Request& getRequest();
	bool isRequestComplete() const;
	bool isResponseReady() const;
	bool isTimedOut(int timeout) const;
	const std::string& getWriteBuffer() const;
	int getClientPort() const;
};

#endif
