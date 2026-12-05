#include "frame.h"

#include <iostream>

bool Frame::load(const std::string& file, float x, float y) {
	this->x = x;
	this->y = y;
	if (!texture.loadFromFile(file)) {
		std::cerr << "Could not load image: " << file << std::endl;
		return false;
	}
	texture.setSmooth(true);
	render.setTexture(texture, true);
	w = static_cast<int>(texture.getSize().x);
	h = static_cast<int>(texture.getSize().y);
	Update();
	return true;
}

void Frame::setOpacity(std::uint8_t opacity) {
	sf::Color color = render.getColor();
	color.a = opacity;
	render.setColor(color);
}

void Frame::Update() {
	render.setPosition(x, y);
}
