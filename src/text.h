#pragma once

#include <SFML/Graphics.hpp>
#include <string>

// A label that can be centred on its x position.
class Text {
public:
	sf::Text render;
	float x = 0;
	float y = 0;
	float r = 0;
	float w = 0;
	float h = 0;
	bool center = false;
	bool display = true;

	Text(const std::string& message, unsigned size, float x, float y, sf::Color color, bool center, const sf::Font& font);
	void Update(const std::string& message);
	void Modify();
};
