#include "CGI.hpp"
#include "Utils.hpp"
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <vector>

CGI::CGI(const std::string& scriptPath, const std::string& cgiPath) 
	: _scriptPath(scriptPath), _cgiPath(cgiPath) {}

void CGI::setupEnvironment(const Request& request) {
	_env["REQUEST_METHOD"] = request.getMethod();
	_env["SCRIPT_FILENAME"] = _scriptPath;
	_env["QUERY_STRING"] = request.getQueryString();
	_env["CONTENT_LENGTH"] = Utils::intToString(request.getBody().length());
	_env["CONTENT_TYPE"] = request.getHeader("Content-Type");
	_env["SERVER_PROTOCOL"] = request.getHttpVersion();
	_env["GATEWAY_INTERFACE"] = "CGI/1.1";
	_env["SERVER_SOFTWARE"] = "webserv/1.0";
	_env["PATH_INFO"] = request.getUri();
	_env["REQUEST_URI"] = request.getUri();
	_env["REDIRECT_STATUS"] = "200";
}

std::string CGI::execute(const Request& request) {
	setupEnvironment(request);
	int pipeIn[2];
	int pipeOut[2];
	if (pipe(pipeIn) < 0 || pipe(pipeOut) < 0)
		return "";
	pid_t pid = fork();
	if (pid < 0) {
		close(pipeIn[0]);
		close(pipeIn[1]);
		close(pipeOut[0]);
		close(pipeOut[1]);
		return "";
	}

	if (pid == 0) {
		close(pipeIn[1]);
		close(pipeOut[0]);
		dup2(pipeIn[0], STDIN_FILENO);
		dup2(pipeOut[1], STDOUT_FILENO);
		close(pipeIn[0]);
		close(pipeOut[1]);
		std::vector<std::string> envStrings;
		for (std::map<std::string, std::string>::iterator it = _env.begin();
			 it != _env.end(); ++it) {
			envStrings.push_back(it->first + "=" + it->second);
		}
		char** envp = new char*[envStrings.size() + 1];
		for (size_t i = 0; i < envStrings.size(); i++) {
			envp[i] = const_cast<char*>(envStrings[i].c_str());
		}
		envp[envStrings.size()] = NULL;
		char* argv[] = {
			const_cast<char*>(_cgiPath.c_str()),
			const_cast<char*>(_scriptPath.c_str()),
			NULL
		};
		execve(_cgiPath.c_str(), argv, envp);
		exit(1);
	}
	close(pipeIn[0]);
	close(pipeOut[1]);
	const std::string& body = request.getBody();
	if (!body.empty())
		write(pipeIn[1], body.c_str(), body.length());
	close(pipeIn[1]);
	std::string output;
	char buffer[4096];
	ssize_t bytesRead;
	while ((bytesRead = read(pipeOut[0], buffer, sizeof(buffer) - 1)) > 0) {
		output.append(buffer, bytesRead);
	}
	close(pipeOut[0]);
	int status;
	waitpid(pid, &status, 0);
	return output;
}
