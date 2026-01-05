#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>

class Utils {
public:
	static std::string trim(const std::string& str);
	static std::string toLower(const std::string& str);
	static bool endsWith(const std::string& str, const std::string& suffix);
	static std::string getCurrentTime();
	static int stringToInt(const std::string& str);
	static std::string intToString(int value);
};

#endif
