#include<SFML/Graphics.hpp>
#include<iostream>

#ifndef BUTTON_H
#define BUTTON_H

class Button {
public:
	sf::Text *label;
	sf::Font font;
	float x;
	float y;
	int w;
	int h;
	std::string text;
	sf::RectangleShape *shape;
	sf::Color c1;
	sf::Color c2;
	int Gradient;
	int Selection;

	bool pressed;
	bool hovered;
	Button(std::string, float, float,int, int, sf::Color, sf::Font *font);
	void Update(float,float, sf::RenderWindow*);
	int Event(sf::Event);
	void Draw(sf::RenderWindow*);
};

#endif
