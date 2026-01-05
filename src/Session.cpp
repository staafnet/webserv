#include "Session.hpp"
#include <sstream>
#include <cstdlib>
#include <ctime>

Session::Session() : _lastAccess(time(NULL)) {}

Session::Session(const std::string& id) : _sessionId(id), _lastAccess(time(NULL)) {}

const std::string& Session::getId() const { return _sessionId; }

void Session::updateAccess() { _lastAccess = time(NULL); }

bool Session::isExpired(int timeoutSeconds) const { return (time(NULL) - _lastAccess) > timeoutSeconds; }

SessionManager::SessionManager(int timeout) : _sessionTimeout(timeout) {
	srand(time(NULL));
}

std::string SessionManager::generateSessionId() const {
	std::stringstream ss;
	ss << "sess_";
	ss << time(NULL);
	ss << "_";
	for (int i = 0; i < 16; i++) {
		ss << "0123456789abcdef"[rand() % 16];
	}
	return ss.str();
}

Session& SessionManager::createSession() {
	std::string id = generateSessionId();
	Session session(id);
	_sessions[id] = session;
	return _sessions[id];
}

Session* SessionManager::getSession(const std::string& id) {
	std::map<std::string, Session>::iterator it = _sessions.find(id);
	if (it != _sessions.end()) {
		if (!it->second.isExpired(_sessionTimeout)) {
			it->second.updateAccess();
			return &it->second;
		} else {
			_sessions.erase(it);
		}
	}
	return NULL;
}
