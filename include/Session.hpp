#ifndef SESSION_HPP
#define SESSION_HPP

#include <string>
#include <map>
#include <ctime>

class Session {
private:
	std::string _sessionId;
	time_t _lastAccess;
public:
	Session();
	Session(const std::string& id);
	const std::string& getId() const;
	void updateAccess();
	bool isExpired(int timeoutSeconds) const;
};

class SessionManager {
private:
	std::map<std::string, Session> _sessions;
	int _sessionTimeout;
	std::string generateSessionId() const;
public:
	SessionManager(int timeout = 3600);
	Session& createSession();
	Session* getSession(const std::string& id);
};

#endif
