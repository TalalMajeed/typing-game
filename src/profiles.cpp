#include "profiles.h"

#include <fstream>
#include <iostream>
#include <sstream>

void Profiles::load(const std::string& path) {
	list.clear();
	active = -1;

	std::ifstream file(path);
	std::string line;
	while (std::getline(file, line)) {
		// Files saved on Windows end each line with \r.
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (line.empty()) {
			continue;
		}

		std::vector<std::string> fields;
		std::istringstream stream(line);
		std::string field;
		while (std::getline(stream, field, ',')) {
			fields.push_back(field);
		}
		if (fields.size() != 5 || fields[0].empty()) {
			std::cerr << "Skipping unreadable profile line: " << line << std::endl;
			continue;
		}

		Profile profile;
		profile.name = fields[0];
		profile.password = fields[1];
		try {
			profile.wpm = std::stoi(fields[2]);
			profile.highScore = std::stoi(fields[3]);
		}
		catch (const std::exception&) {
			std::cerr << "Skipping unreadable profile line: " << line << std::endl;
			continue;
		}
		if (fields[4] == "1") {
			active = static_cast<int>(list.size());
		}
		list.push_back(profile);
	}

	if (active < 0 && !list.empty()) {
		active = 0;
	}
}

bool Profiles::save(const std::string& path) const {
	std::ofstream file(path);
	if (!file) {
		std::cerr << "Could not save profiles to " << path << std::endl;
		return false;
	}
	for (std::size_t i = 0; i < list.size(); ++i) {
		const Profile& p = list[i];
		file << p.name << ',' << p.password << ',' << p.wpm << ',' << p.highScore << ','
			<< (static_cast<int>(i) == active ? 1 : 0) << '\n';
	}
	return true;
}

Profile* Profiles::current() {
	if (active < 0 || active >= static_cast<int>(list.size())) {
		return nullptr;
	}
	return &list[active];
}

bool Profiles::exists(const std::string& name) const {
	for (const Profile& p : list) {
		if (p.name == name) {
			return true;
		}
	}
	return false;
}

int Profiles::find(const std::string& name, const std::string& password) const {
	for (std::size_t i = 0; i < list.size(); ++i) {
		if (list[i].name == name && list[i].password == password) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

int Profiles::add(const std::string& name, const std::string& password) {
	list.push_back({name, password, 0, 0});
	active = static_cast<int>(list.size()) - 1;
	return active;
}
