#ifndef LOCATIONCONFIG_HPP
#define LOCATIONCONFIG_HPP

#include <string>
#include <vector>
#include <map>

class LocationConfig {
private:
	std::string _path;
	std::string _root;
	std::vector<std::string> _allowedMethods;
	std::string _redirect;
	bool _autoindex;
	std::vector<std::string> _index;
	std::string _uploadPath;
	bool _uploadEnable;
	std::map<std::string, std::string> _cgiExtensions;
public:
	LocationConfig(const std::string& path);
	void setRoot(const std::string& root);
	void addAllowedMethod(const std::string& method);
	void setRedirect(const std::string& redirect);
	void setAutoindex(bool autoindex);
	void addIndex(const std::string& index);
	void setUploadPath(const std::string& path);
	void setUploadEnable(bool enable);
	void addCgiExtension(const std::string& ext, const std::string& path);
	const std::string& getPath() const;
	const std::string& getRoot() const;
	bool isMethodAllowed(const std::string& method) const;
	const std::string& getRedirect() const;
	bool getAutoindex() const;
	const std::vector<std::string>& getIndex() const;
	const std::string& getUploadPath() const;
	bool getUploadEnable() const;
	std::string getCgiPath(const std::string& ext) const;
};

#endif
