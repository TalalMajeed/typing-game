#pragma once

#include <SFML/Graphics/Color.hpp>
#include <cstdint>
#include <string>

// Window size, shared by every screen.
constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

// Shared colours.
const sf::Color kAccent(40, 59, 144);
const sf::Color kSky(120, 182, 230);
const sf::Color kInk(60, 60, 60);
const sf::Color kWarning(235, 52, 88);
const sf::Color kProgress(99, 158, 230);

// Resolves a file inside the assets folder. Uses ./assets when the game is
// started from the project folder, otherwise the folder recorded at build time.
std::string assetPath(const std::string& name);

// Lowers a colour channel by `step`, snapping to 0 once it is at or below `floor`,
// without wrapping round below zero.
inline std::uint8_t fadeChannel(std::uint8_t value, int step, int floor) {
	if (value <= floor || value <= step) {
		return 0;
	}
	return static_cast<std::uint8_t>(value - step);
}
