#include<SFML/Graphics.hpp>
#include<iostream>
#include "frame.h"

Frame::Frame(std::string file, float x, float y, bool display) {
	if (LoadImg(file)) {
		this->x = x;
		this->y = y;
		this->display = display;
		render.setPosition(x, y);
	}

}

bool Frame::LoadImg(std::string file) {
	try {
		texture.loadFromFile(file);
		texture.setSmooth(true);
		render.setTexture(texture);
		this->w = texture.getSize().x;
		this->h = texture.getSize().y;
		return true;
	}
	catch (std::exception e) {
		std::cout << "Error loading image: " << file << std::endl;
		return false;
	}
}

void Frame::setOpacity(int opacity) {
	sf::Color color = render.getColor();
	color.a = opacity;
	render.setColor(color);
}

void Frame::Update() {
	render.setPosition(x, y);
}
