#include "Client.hpp"
#include <unistd.h>
#include <sys/time.h>

Client::Client(int fd, const std::string& ip, int port) : _fd(fd), _requestComplete(false), _responseReady(false), _clientIp(ip), _clientPort(port) {
	gettimeofday(&_lastActivity, NULL);
}

Client::~Client() {}

ssize_t Client::readData() {
	char buffer[4096];
	ssize_t bytesRead = read(_fd, buffer, sizeof(buffer) - 1);
	if (bytesRead > 0) {
		_readBuffer.append(buffer, bytesRead);
		gettimeofday(&_lastActivity, NULL);
	}
	return bytesRead;
}

ssize_t Client::writeData() {
	if (_writeBuffer.empty())
		return 0;
	ssize_t bytesWritten = write(_fd, _writeBuffer.c_str(), _writeBuffer.length());
	if (bytesWritten > 0) {
		_writeBuffer.erase(0, bytesWritten);
		gettimeofday(&_lastActivity, NULL);
		if (_writeBuffer.empty())
			_responseReady = false;
	}
	return bytesWritten;
}

void Client::processRequest() {
	if (_readBuffer.find("\r\n\r\n") != std::string::npos)
		_requestComplete = _request.parse(_readBuffer);
}

void Client::prepareResponse(const Response& response) {
	_writeBuffer = response.build();
	_responseReady = true;
}

Request& Client::getRequest() { return _request; }

bool Client::isRequestComplete() const { return _requestComplete; }

bool Client::isResponseReady() const { return _responseReady; }

bool Client::isTimedOut(int timeout) const {
	struct timeval now;
	gettimeofday(&now, NULL);
	long elapsed = (now.tv_sec - _lastActivity.tv_sec) * 1000 + (now.tv_usec - _lastActivity.tv_usec) / 1000;
	return elapsed > timeout * 1000;
}

const std::string& Client::getWriteBuffer() const { return _writeBuffer; }

int Client::getClientPort() const { return _clientPort; }