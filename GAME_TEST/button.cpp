#include<SFML/Graphics.hpp>
#include<iostream>
#include "button.h"

Button::Button(std::string text, float x, float y, int w, int h, sf::Color c2, sf::Font* font) {
	this->x = x;
	this->y = y;
	this->w = w;
	this->h = h;
	this->text = text;
	this->pressed = false;
	this->hovered = false;
	this->font = *font;
	label = new sf::Text();
	label->setFont(this->font);
	label->setString(text);
	label->setCharacterSize(22);
	label->setFillColor(sf::Color::White);
	sf::FloatRect textRect = label->getLocalBounds();
	label->setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
	label->setPosition(sf::Vector2f(x + w / 2.0f, y + h / 2.0f));
	this->shape = new sf::RectangleShape(sf::Vector2f(w, h));
	this->shape->setPosition(x, y);
	this->shape->setFillColor(c2);
	this->shape->setOutlineColor(c2);
	this->shape->setOutlineThickness(2);
	this->c1 = sf::Color::White;
	this->c2 = c2;
	this->Gradient = 255;
	this->Selection = 0;
}

void Button::Update(float mx, float my, sf::RenderWindow* window) {
	if ((this->hovered || this->Selection) && this->shape->getFillColor().a > 0) {
		this->Gradient -= 15;
		sf::Color x = this->shape->getFillColor();
		x.a = this->Gradient;
		this->shape->setFillColor(x);
	}
	if (!(this->hovered || this->Selection) && this->shape->getFillColor().a < 255) {
		this->Gradient += 15;
		sf::Color x = this->shape->getFillColor();
		x.a = this->Gradient;
		this->shape->setFillColor(x);
	}
	if ((this->hovered || this->Selection)) {
		sf::Color x = this->label->getFillColor();
		if (x.r > c2.r + 15) {
			x.r -= 15;
		}
		if (x.g > c2.g + 15) {
			x.g -= 15;
		}
		if (x.b > c2.b + 15) {
			x.b -= 15;
		}
		this->label->setFillColor(x);
	}
	else {
		sf::Color x = this->label->getFillColor();
		if (x.r < c1.r - 15) {
			x.r += 15;
		}
		if (x.g < c1.g - 15) {
			x.g += 15;
		}
		if (x.b < c1.b - 15) {
			x.b += 15;
		}
		this->label->setFillColor(x);
	}
	if (mx > this->x && mx < this->x + this->w && my > this->y && my < this->y + this->h) {
		this->hovered = true;
	}
	else {
		this->hovered = false;
	}
}

int Button::Event(sf::Event event) {
	if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && this->hovered) {
		this->pressed = true;
		return 1;
	}
	else {
		this->pressed = false;
		return 0;
	}
}

void Button::Draw(sf::RenderWindow* window) {
	window->draw(*this->shape);
	window->draw(*this->label);
}