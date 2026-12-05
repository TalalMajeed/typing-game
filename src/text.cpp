#include "text.h"

Text::Text(const std::string& message, unsigned size, float x, float y, sf::Color color, bool center, const sf::Font& font)
	: x(x), y(y), center(center) {
	render.setFont(font);
	render.setCharacterSize(size);
	render.setFillColor(color);
	Update(message);
}

void Text::Update(const std::string& message) {
	render.setString(message);
	sf::FloatRect bounds = render.getLocalBounds();
	w = bounds.width;
	h = bounds.height;
	Modify();
}

void Text::Modify() {
	// Whole pixels keep the text sharp.
	int cx = static_cast<int>(render.getLocalBounds().width);
	int nx = center ? static_cast<int>(x - cx / 2) : static_cast<int>(x);
	render.setPosition(static_cast<float>(nx), y);
	render.setRotation(r);
}
