#pragma once

#include <SFML/Graphics.hpp>
#include <string>

// An image with its own texture. Not copyable: the sprite points at the texture.
class Frame {
public:
	float x = 0;
	float y = 0;
	int w = 0;
	int h = 0;

	sf::Texture texture;
	sf::Sprite render;

	Frame() = default;
	Frame(const Frame&) = delete;
	Frame& operator=(const Frame&) = delete;

	bool load(const std::string& file, float x, float y);
	void setOpacity(std::uint8_t opacity);
	void Update();
};
