#include<SFML/Graphics.hpp>
#include<iostream>

#ifndef FRAME_H
#define FRAME_H

class Frame {
public:
	float x = 0;
	float y = 0;
	int w;
	int h;
	bool display;

	sf::Texture texture;
	sf::Sprite render;

	Frame(std::string, float, float, bool);
	bool LoadImg(std::string);
	void setOpacity(int);
	void Update();
};

#endif
