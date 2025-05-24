#include<SFML/Graphics.hpp>
#include<iostream>
#include "input.h"

Input::Input(std::string text, float x, float y, int w, int h, int max, sf::Color c2, sf::Font* font) {
	this->x = x;
	this->y = y;
	this->w = w;
	this->h = h;
	this->max = max;
	this->text = "";
	this->placeholder = text;
	this->pressed = false;
	this->hovered = false;
	this->font = *font;
	label = new sf::Text();
	label->setFont(this->font);
	label->setString("");
	label->setCharacterSize(22);
	label->setFillColor(c2);
	hint = new sf::Text();
	hint->setFont(this->font);
	hint->setString(this->placeholder);
	hint->setCharacterSize(22);
	hint->setFillColor(sf::Color(c2.r,c2.g,c2.b,160));
	sf::FloatRect textRect = hint->getLocalBounds();
	label->setOrigin(0, textRect.top + textRect.height / 2.0f);
	label->setPosition(sf::Vector2f(x + 20, y + h / 2.0f));

	hint->setOrigin(0, textRect.top + textRect.height / 2.0f);
	hint->setPosition(label->getPosition().x,label->getPosition().y);

	this->shape = new sf::RectangleShape(sf::Vector2f(w, h));
	this->shape->setPosition(x, y);
	this->shape->setFillColor(sf::Color::Transparent);
	this->shape->setOutlineColor(c2);
	this->shape->setOutlineThickness(2);
	this->c1 = sf::Color::White;
	this->c2 = c2;
	this->Gradient = 255;

	this->cursor = new sf::RectangleShape(sf::Vector2f(2, 34));
	this->cursor->setOrigin(0, 17);
	this->cursor->setPosition(x + 20 + label->getLocalBounds().width + 2, y + h/2);
	this->cursor->setFillColor(c2);

}

void Input::Reset() {
	this->text = "";
	this->label->setString("");
	this->cursor->setPosition(x + 20 + label->getLocalBounds().width + 2, y + h / 2);
	this->pressed = false;
	this->hovered = false;
}
void Input::Update(float mx, float my, sf::RenderWindow* window) {
	if (mx > this->x && mx < this->x + this->w && my > this->y && my < this->y + this->h) {
		this->hovered = true;
	}
	else {
		this->hovered = false;
	}
}

void Input::Event(sf::Event event) {
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
		if (this->hovered) {
			this->pressed = true;
			timer = 0;
			trigger = 1;
		}
		else {
			this->pressed = false;
		}
	}
	if (this->pressed) {
		if (event.type == sf::Event::TextEntered) {
			if (event.text.unicode < 128) {
				if (event.text.unicode == 8) {
					if (this->text.size() > 0) {
						this->text.pop_back();
					}
				}
				else {
					if (this->text.size() < this->max) {
						this->text += static_cast<char>(event.text.unicode);
					}
				}
				label->setString(this->text);
				sf::FloatRect textRect = label->getLocalBounds();
				label->setPosition(sf::Vector2f(x + 20, label->getPosition().y));
				this->cursor->setPosition(x + 20 + textRect.width + 2, cursor->getPosition().y);
			}
			
		}
	}
}

void Input::Draw(sf::RenderWindow* window) {
	window->draw(*this->shape);
	window->draw(*this->label);
	if (this->pressed) {
		timer++;
		if (timer > 70) {
			timer = 0;
			trigger *= -1;
		}
		if (trigger > 0) {
			window->draw(*this->cursor);
		}
	}
	if (this->text.size() == 0 && !this->pressed)
		window->draw(*this->hint);
}