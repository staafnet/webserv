#include "LocationConfig.hpp"
#include <algorithm>

LocationConfig::LocationConfig(const std::string& path) : _path(path), _autoindex(false), _uploadEnable(false) {}

void LocationConfig::setRoot(const std::string& root) { _root = root; }

void LocationConfig::addAllowedMethod(const std::string& method) { _allowedMethods.push_back(method); }

void LocationConfig::setRedirect(const std::string& redirect) { _redirect = redirect; }

void LocationConfig::setAutoindex(bool autoindex) { _autoindex = autoindex; }

void LocationConfig::addIndex(const std::string& index) { _index.push_back(index); }

void LocationConfig::setUploadPath(const std::string& path) { _uploadPath = path; }

void LocationConfig::setUploadEnable(bool enable) { _uploadEnable = enable; }

void LocationConfig::addCgiExtension(const std::string& ext, const std::string& path) { _cgiExtensions[ext] = path; }

const std::string& LocationConfig::getPath() const { return _path; }

const std::string& LocationConfig::getRoot() const { return _root; }

bool LocationConfig::isMethodAllowed(const std::string& method) const {
	if (_allowedMethods.empty())
		return true;
	return std::find(_allowedMethods.begin(), _allowedMethods.end(), method) != _allowedMethods.end();
}

const std::string& LocationConfig::getRedirect() const { return _redirect; }

bool LocationConfig::getAutoindex() const { return _autoindex; }

const std::vector<std::string>& LocationConfig::getIndex() const { return _index; }

const std::string& LocationConfig::getUploadPath() const { return _uploadPath; }

bool LocationConfig::getUploadEnable() const { return _uploadEnable; }

std::string LocationConfig::getCgiPath(const std::string& ext) const {
	std::map<std::string, std::string>::const_iterator it = _cgiExtensions.find(ext);
	if (it != _cgiExtensions.end())
		return it->second;
	return "";
}
