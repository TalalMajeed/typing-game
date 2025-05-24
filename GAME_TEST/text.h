#include<SFML/Graphics.hpp>
#include<iostream>

#ifndef TEXT_H
#define TEXT_H

class Text {
public:
	sf::Text render;
	sf::Font font;
	float x;
	float y;
	int r;
	int cx;
	int nx;
	float w;
	float h;
	bool center;
	bool display;
	Text(std::string, int, float, float, sf::Color, bool, sf::Font* font);
	void Update(std::string);
	void Modify();
};

#endif