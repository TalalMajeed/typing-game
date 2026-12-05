#pragma once

#include <SFML/Graphics.hpp>
#include <string>

// A single-line text field. Accepts printable ASCII except commas, which the
// profile file uses as its separator.
class Input {
public:
	bool hovered = false;
	bool focused = false;

	Input(const std::string& placeholder, float x, float y, float w, float h, std::size_t max, sf::Color color, const sf::Font& font, bool masked = false);
	void Update(float mx, float my);
	void Event(const sf::Event& event);
	void Draw(sf::RenderTarget& target);
	void Reset();
	const std::string& value() const { return text; }

private:
	sf::Text label;
	sf::Text hint;
	sf::RectangleShape shape;
	sf::RectangleShape cursor;
	float x, y, w, h;
	std::size_t max;
	bool masked;
	std::string text;
	int timer = 0;
	bool cursorVisible = true;

	void refresh();
};
