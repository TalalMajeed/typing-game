#include<SFML/Graphics.hpp>
#include<iostream>
#include "text.h"

#ifndef BOMB_H
#define BOMB_H

class Bomb {
public:
	float x = 800;
	float y = 0;
	float iy = 0;
	int w;
	int h;
	bool display;
	int SW;
	int SH;
	float vspeed;
	float hspeed;
	float angle;
	bool complete;
	std::string text;
	std::string text2;
	std::string initial;
	Text* t1;
	Text* t2;
	int startw;
	bool finish;
	bool collision;
	bool active;

	sf::Sprite render;

	Bomb(std::string, int, int, float, bool, sf::Texture*, sf::Font*);
	void Event(sf::Event, int*, int*);
	void Reset(std::string);
	void Update();
	void Draw(sf::RenderWindow*);
};

#endif
