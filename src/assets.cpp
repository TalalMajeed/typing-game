#include "config.h"

#include <filesystem>

#ifndef TYPING_GAME_ASSET_DIR
#define TYPING_GAME_ASSET_DIR "assets"
#endif

std::string assetPath(const std::string& name) {
	static const std::string dir = std::filesystem::is_directory("assets") ? "assets" : TYPING_GAME_ASSET_DIR;
	return dir + "/" + name;
}
