#include<SFML/Graphics.hpp>
#include<iostream>
#include "text.h"

Text::Text(std::string message, int size, float x, float y, sf::Color color, bool center, sf::Font* font) {
	this->x = x;
	this->y = y;
	this->cx = 0;
	this->nx = 0;
	this->r = 0;
	this->center = center;
	render.setFont(*font);
	render.setString(message);
	render.setCharacterSize(size);
	if (center) {
		this->cx = render.getLocalBounds().width;
		this->nx = x - (cx / 2);
	}
	else {
		this->nx = x;
	}
	render.setFillColor(color);
	render.setPosition(nx, y);
	this->w = (float)render.getGlobalBounds().width;
	this->h = (float)render.getGlobalBounds().height;
	this->display = true;
}

void Text::Update(std::string message) {
	render.setString(message);
	this->w = static_cast<float>(render.getGlobalBounds().width);
	this->h = static_cast<float>(render.getGlobalBounds().height);

	if (center) {
		cx = render.getLocalBounds().width;
		nx = 0;
		nx = x - cx / 2;
	}
	else {
		nx = x;
	}
	render.setPosition(nx, y);
}

void Text::Modify() {
	if (center) {
		cx = render.getLocalBounds().width;
		nx = 0;
		nx = x - cx / 2;
	}
	else {
		nx = x;
	}
	render.setPosition(nx, y);
	render.setRotation(r);
}
