#include<SFML/Graphics.hpp>
#include<iostream>

#ifndef PLANE_H
#define PLANE_H

class Plane {
public:
	float x;
	float y;
	float iy;
	int w;
	int h;
	int SW;
	int SH;
	int limit;
	bool start;
	float speed;
	float acc;
	bool collision;
	int timer;
	bool active;
	std::vector<sf::CircleShape*> collisions;

	sf::Sprite render;

	Plane(float, int, int, bool, sf::Texture*);
	void Reset();
	void Update();
	void Draw(sf::RenderWindow*);
};

#endif
