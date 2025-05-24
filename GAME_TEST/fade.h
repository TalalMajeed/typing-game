#include<SFML/Graphics.hpp>
#include<iostream>

#ifndef FADE_H
#define FADE_H

class Fade {
public:
	int x;
	int y;
	int w;
	int h;
	int t1;
	int t2;
	int display;
	sf::RectangleShape* shape;

	Fade(int, int, int, int);
	void FadeIn(sf::RenderWindow*, void (*)());
	void FadeOut(sf::RenderWindow*, int*);
};

#endif
