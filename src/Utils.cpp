#include "Utils.hpp"
#include <algorithm>
#include <sstream>
#include <ctime>
#include <cctype>

std::string Utils::trim(const std::string& str) {
	size_t start = 0;
	size_t end = str.length();
	while (start < end && std::isspace(str[start]))
		start++;
	while (end > start && std::isspace(str[end - 1]))
		end--;
	return str.substr(start, end - start);
}

std::string Utils::toLower(const std::string& str) {
	std::string result = str;
	std::transform(result.begin(), result.end(), result.begin(), ::tolower);
	return result;
}

bool Utils::endsWith(const std::string& str, const std::string& suffix) {
	if (suffix.length() > str.length())
		return false;
	return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
}

std::string Utils::getCurrentTime() {
	time_t now = time(0);
	char buf[80];
	strftime(buf, sizeof(buf), "%a, %d %b %Y %H:%M:%S GMT", gmtime(&now));
	return std::string(buf);
}

int Utils::stringToInt(const std::string& str) {
	std::istringstream ss(str);
	int result;
	ss >> result;
	return result;
}

std::string Utils::intToString(int value) {
	std::ostringstream ss;
	ss << value;
	return ss.str();
}
