#include<SFML/Graphics.hpp>
#include<iostream>

#ifndef INPUT_H
#define INPUT_H

class Input {
public:
	sf::Text* label;
	sf::Text* hint;
	sf::Font font;
	float x;
	float y;
	int w;
	int h;
	int timer;
	int trigger;
	int max;
	std::string text;
	std::string placeholder;
	sf::RectangleShape* shape;
	sf::RectangleShape* cursor;
	sf::Color c1;
	sf::Color c2;
	int Gradient;

	bool pressed;
	bool hovered;
	Input(std::string, float, float, int, int, int, sf::Color, sf::Font* font);
	void Update(float, float, sf::RenderWindow*);
	void Event(sf::Event);
	void Draw(sf::RenderWindow*);
	void Reset();
};

#endif
