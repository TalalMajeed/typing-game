#pragma once

#include <SFML/Graphics.hpp>

// Black overlay used between screens. Each screen calls fadeOut() until it
// finishes, then fadeIn() when it wants to leave; fadeIn() returns true once
// the screen is black and the next screen can start.
class Fade {
public:
	Fade(float w, float h);
	bool fadeOut(sf::RenderTarget& target);
	bool fadeIn(sf::RenderTarget& target);
	std::uint8_t alpha() const;

private:
	sf::RectangleShape shape;
	int heldBlack = 0;
	int heldBeforeFade = 0;
	void setAlpha(int alpha);
};
