#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "text.h"

// A bomb carrying a word. x and y are its top-left corner.
class Bomb {
public:
	float x = -200;
	float y = 0;
	float w = 0;
	float h = 0;
	bool active = false;   // on screen and moving
	bool complete = false; // word typed, falling away
	bool collision = false; // hit its plane
	bool finish = false;   // level is ending: retire instead of respawning
	std::string initial;   // the full word, empty once retired

	Bomb(float y, const sf::Texture& texture, const sf::Font& font);
	void Reset(const std::string& word, float startX);
	void Retire();
	bool Type(char c);
	char nextLetter() const { return text.empty() ? '\0' : text[0]; }
	bool targetable() const { return active && !complete && !collision && !text.empty(); }
	std::uint8_t alpha() const { return render.getColor().a; }
	void Update();
	void Draw(sf::RenderTarget& target) const;

private:
	float iy;
	float hspeed = 0;
	float vspeed = 0;
	float angle = 0;
	float startw = 0;
	std::string text;  // letters still to type
	std::string text2; // letters already typed
	Text t1;
	Text t2;
	sf::Sprite render;

	void restart(float startX, float speed);
	void refreshText();
	void place();
};
