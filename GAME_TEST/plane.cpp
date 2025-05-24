#include<SFML/Graphics.hpp>
#include<iostream>
#include "plane.h"

Plane::Plane(float y, int SW, int SH, bool active, sf::Texture* texture) {
	this->SW = SW;
	this->SH = SH;
	this->x = -200;
	this->y = y;
	this->iy = y;
	this->active = active;
	this->render.setTexture(*texture);
	this->render.setPosition(this->x, this->y);
	this->w = this->render.getGlobalBounds().width;
	this->h = this->render.getGlobalBounds().height;
	this->acc = -0.009;
	this->speed = 2;
	this->limit = 30;
	this->start = true;
	this->collision = false;
	this->timer = 0;
	this->active = false;

	for (int i = 0; i < 5; i++) {
		collisions.push_back(new sf::CircleShape(0));
		collisions[i]->setFillColor(sf::Color(110, 110, 110, 210));
	}
}

void Plane::Reset() {
	this->x = -200;
	this->y = this->iy;
	this->render.setPosition(this->x, this->y);
	this->limit = 30;
	this->speed = 2;
	this->start = true;
	this->collision = false;
	this->timer = 0;
	this->active = false;
	this->render.setColor(sf::Color(255, 255, 255, 255));
	for (int i = 0; i < 5; i++) {
		collisions[i]->setRadius(0);
		collisions[i]->setFillColor(sf::Color(110, 110, 110, 210));
	}

}

void Plane::Update() {
	if (this->active) {
		if (this->start) {
			if (this->speed > 0) {
				this->speed += this->acc;
			}
			else {
				this->speed = 0;
			}
		}
		else {
			if (this->speed < 2) {
				this->speed -= this->acc;
			}
			else {
				this->speed = 2;
			}
		}

		if (this->x < this->limit && !this->collision) {
			this->x += this->speed;
			this->render.setPosition(this->x, this->y);
		}

		if (this->collision) {
			timer++;
			if (this->render.getColor().a > 5) {
				sf::Color color = this->render.getColor();
				color.a -= 10;
				this->render.setColor(color);
			}
			else {
				this->render.setColor(sf::Color(255, 255, 255, 0));
			}

			if (collisions[0]->getRadius() < 24) {
				collisions[0]->setOrigin(collisions[0]->getRadius(), collisions[0]->getRadius());
				collisions[0]->setRadius(collisions[0]->getRadius() + 0.6);
			}
			if (collisions[1]->getRadius() < 16) {
				collisions[1]->setOrigin(collisions[1]->getRadius(), collisions[1]->getRadius());
				collisions[1]->setRadius(collisions[1]->getRadius() + 0.4);
			}
			if (collisions[2]->getRadius() < 30) {
				collisions[2]->setOrigin(collisions[2]->getRadius(), collisions[2]->getRadius());
				collisions[2]->setRadius(collisions[2]->getRadius() + 0.8);
			}
			if (collisions[3]->getRadius() < 32) {
				collisions[3]->setOrigin(collisions[3]->getRadius(), collisions[3]->getRadius());
				collisions[3]->setRadius(collisions[3]->getRadius() + 0.8);
			}
			if (collisions[4]->getRadius() < 16) {
				collisions[4]->setOrigin(collisions[4]->getRadius(), collisions[4]->getRadius());
				collisions[4]->setRadius(collisions[4]->getRadius() + 0.4);
			}
			if (timer > 200) {
				for (int i = 0; i < 5; i++) {
					if (collisions[i]->getFillColor().a > 5) {
						sf::Color color = collisions[i]->getFillColor();
						color.a -= 10;
						collisions[i]->setFillColor(color);
					}
					else {
						collisions[i]->setFillColor(sf::Color(110, 110, 110, 0));
						this->active = false;
					}
				}
			}
			this->collisions[0]->setPosition(this->x + 70, this->y + 25);
			this->collisions[1]->setPosition(this->x + 45, this->y + 35);
			this->collisions[2]->setPosition(this->x + 110, this->y + 20);
			this->collisions[3]->setPosition(this->x + 30, this->y + 20);
			this->collisions[4]->setPosition(this->x + 90, this->y + 10);
		}
	}

}

void Plane::Draw(sf::RenderWindow *window) {
	if (this->active) {
		window->draw(this->render);
		if (this->collision) {
			for (int i = 0; i < 5; i++) {
				window->draw(*collisions[i]);
			}
		}
	}
}