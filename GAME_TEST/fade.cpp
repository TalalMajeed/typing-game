#include<SFML/Graphics.hpp>
#include<iostream>
#include "fade.h"

Fade::Fade(int x, int y, int w, int h) {
	this->x = x;
	this->y = y;
	this->w = w;
	this->h = h;
	this->shape = new sf::RectangleShape(sf::Vector2f(w, h));
	this->shape->setPosition(x, y);
	this->shape->setFillColor(sf::Color::Black);
	this->t1 = 0;
	this->t2 = 0;
	this->display = 0;
}

void Fade::FadeIn(sf::RenderWindow* window, void (*func)()) {
	if (this->shape->getFillColor().a < 255) {
		this->shape->setFillColor(sf::Color(0,0,0, this->shape->getFillColor().a + 5));
	}
	else {
		this->t1++;
		this->shape->setFillColor(sf::Color(0, 0, 0,255));
		if (this->t1 > 10) {
			t2 = 0;
			func();
		}

	}
	window->draw(*this->shape);
}

void Fade::FadeOut(sf::RenderWindow* window, int* end) {
	t2++;
	if (t2 > 50) {
		t1 = 0;
		if (this->shape->getFillColor().a > 10) {
			this->shape->setFillColor(sf::Color(0, 0, 0, this->shape->getFillColor().a - 5));
			window->draw(*this->shape);
		}
		else if (this->shape->getFillColor().a != 0) {
			this->shape->setFillColor(sf::Color(0, 0, 0, 0));
			*end = 1;
		}
	}
	else {
		window->draw(*this->shape);
	}

}