#include <iostream>
#include "Server.hpp"

int main(int argc, char **argv) {
	if (argc > 2) {
		std::cerr << "Usage: " << argv[0] << " [config_file]" << std::endl;
		return 1;
	}
	std::string configFile;
	if (argc == 2)
		configFile = "config/" + std::string(argv[1]);
	else
		configFile = "config/default.conf";
	try {
		Server server(configFile);
		server.run();
	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}