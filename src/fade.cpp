#include "fade.h"

#include <algorithm>

Fade::Fade(float w, float h) : shape(sf::Vector2f(w, h)) {
	shape.setFillColor(sf::Color::Black);
}

std::uint8_t Fade::alpha() const {
	return shape.getFillColor().a;
}

void Fade::setAlpha(int alpha) {
	shape.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>(std::clamp(alpha, 0, 255))));
}

bool Fade::fadeOut(sf::RenderTarget& target) {
	heldBlack = 0;
	if (alpha() == 0) {
		return true;
	}
	// Stay black for a moment before revealing the screen.
	if (++heldBeforeFade <= 50) {
		target.draw(shape);
		return false;
	}
	if (alpha() > 10) {
		setAlpha(alpha() - 5);
		target.draw(shape);
		return false;
	}
	setAlpha(0);
	return true;
}

bool Fade::fadeIn(sf::RenderTarget& target) {
	heldBeforeFade = 0;
	if (alpha() < 255) {
		setAlpha(alpha() + 5);
	}
	else {
		++heldBlack;
	}
	target.draw(shape);
	return heldBlack > 10;
}
