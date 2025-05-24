#include<SFML/Graphics.hpp>
#include<iostream>
#include "bomb.h"
#include "text.h"
#include<stdlib.h>

Bomb::Bomb(std::string text, int SW, int SH, float y, bool display, sf::Texture* texture, sf::Font* font) {
	this->initial = text;
	this->complete = false;
	this->SW = SW;
	this->SH = SH;
	this->x = SW + 300;
	this->y = y;
	this->iy = y;
	this->text = text;
	this->display = display;
	this->render.setTexture(*texture);
	this->render.setPosition(this->x, this->y);
	this->render.setOrigin(this->w / 2.0f, this->h / 2.0f);
	this->w = this->render.getGlobalBounds().width;
	this->h = this->render.getGlobalBounds().height;
	this->t1 = new Text(this->text, 18, 0, 0, sf::Color::White, false, font);
	this->t2 = new Text("", 18, 0, 0, sf::Color::Yellow, false, font);
	this->startw = this->t1->w;
	this->t1->y = this->y + this->h / 2 - this->t1->h / 2 - 6;
	this->t2->y = this->y + this->h / 2 - this->t1->h / 2 - 6;
	this->complete = false;
	this->vspeed = 0;
	this->hspeed = 1;
	this->collision = false;
	this->active = false;
}

void Bomb::Reset(std::string text) {
	this->initial = text;

	if (!this->finish) {
		this->hspeed = 1;
		this->text = text;
		this->text2 = "";
		this->x = this->SW + rand() % 200;
		this->y = this->iy;
	}
	else {
		this->hspeed = 0;
		this->text = "";
		this->text2 = "";
		this->x = -200;
		this->y = this->iy;
		this->active = false;
	}

	this->t1->Update(this->text);
	this->t1->Modify();
	this->t2->Update(this->text2);
	this->t2->Modify();
	this->t1->y = this->y + this->h / 2 - this->t1->h / 2 - 6;
	this->t2->y = this->y + this->h / 2 - this->t1->h / 2 - 6;
	this->startw = this->t1->w;
	this->complete = false;
	this->vspeed = 0;
	this->angle = 0;
	this->render.setRotation(0);
	this->render.setColor(sf::Color(255, 255, 255, 255));
	this->t1->render.setFillColor(sf::Color(255, 255, 255, 255));
	this->t2->render.setFillColor(sf::Color(255, 255, 0, 255));

	this->collision = false;

}

void Bomb::Update() {
	if (this->active) {
		this->x -= this->hspeed;
		this->render.setPosition(this->x, this->y);
		this->t1->x = this->x + this->w / 2.0f - this->startw / 2.0f + (this->startw - this->t1->w) - 18.0f;
		this->t2->x = this->x + this->w / 2.0f - this->startw / 2.0f - 16.0f - 1;
		this->t1->Modify();
		this->t2->Modify();
		if (this->complete) {
			if (this->vspeed < 3) {
				this->vspeed += 0.01;
				angle += 0.002;
			}

			if (this->render.getColor().a > 2) {
				sf::Color color = this->render.getColor();
				color.a -= 2;
				this->render.setColor(color);
			}
			else {
				this->render.setColor(sf::Color(255, 255, 255, 0));
			}

			this->y += this->vspeed;

			this->render.setRotation(this->render.getRotation() - angle);
		}
		if (this->collision) {
			if (this->render.getColor().a > 5) {
				sf::Color color = this->render.getColor();
				color.a -= 10;
				this->render.setColor(color);
			}
			else {
				this->render.setColor(sf::Color(255, 255, 255, 0));
			}
			if (this->t1->render.getFillColor().a > 5) {
				sf::Color color = this->t1->render.getFillColor();
				color.a -= 10;
				this->t1->render.setFillColor(color);
			}
			else {
				this->t1->render.setFillColor(sf::Color(255, 255, 255, 0));
			}
			if (this->t2->render.getFillColor().a > 5) {
				sf::Color color = this->t2->render.getFillColor();
				color.a -= 10;
				this->t2->render.setFillColor(color);
			}
			else {
				this->t2->render.setFillColor(sf::Color(255, 255, 255, 0));
			}
		}
	}
}

void Bomb::Event(sf::Event e, int* score, int* mistakes) {
	if (e.type == sf::Event::TextEntered) {
		if (e.text.unicode == this->text[0]) {
			*score += 5;
			this->text.erase(0, 1);
			this->text2 += e.text.unicode;
			this->t1->Update(this->text);
			this->t1->Modify();
			this->t2->Update(this->text2);
			this->t2->Modify();

			if (this->initial == this->text2) {
				this->complete = true;
				this->t1->Update("");
				this->t1->Modify();
				this->t2->Update("");
				this->t2->Modify();
			}
		}
		else {
			if (*score > 0) {
				*score -= 1;
				*mistakes += 1;
			}
		}
	}
}

void Bomb::Draw(sf::RenderWindow* window) {
	if (this->active) {
		window->draw(this->render);
		window->draw(this->t1->render);
		window->draw(this->t2->render);
	}
}