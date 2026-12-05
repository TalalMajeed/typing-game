#pragma once

#include <string>
#include <vector>

struct Profile {
	std::string name;
	std::string password;
	int wpm = 0;       // best words per minute
	int highScore = 0;
};

// Player profiles, stored one per line as name,password,wpm,highScore,active.
class Profiles {
public:
	std::vector<Profile> list;
	int active = -1;

	void load(const std::string& path);
	bool save(const std::string& path) const;

	bool empty() const { return list.empty(); }
	Profile* current();
	bool exists(const std::string& name) const;
	int find(const std::string& name, const std::string& password) const;
	int add(const std::string& name, const std::string& password);
};
