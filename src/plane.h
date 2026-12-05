#pragma once

#include <SFML/Graphics.hpp>
#include <array>

class Plane {
public:
	float x = -200;
	float y = 0;
	float w = 0;
	float h = 0;
	float limit = 30;
	float speed = 2;
	bool start = true;
	bool collision = false;
	bool active = false;

	Plane(float y, const sf::Texture& texture);
	void Reset();
	void Update();
	void Draw(sf::RenderTarget& target) const;

private:
	static constexpr float acc = -0.009f;
	float iy;
	int timer = 0;
	sf::Sprite render;
	std::array<sf::CircleShape, 5> smoke;
};
