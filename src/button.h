#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button {
public:
	bool hovered = false;
	bool selected = false;

	Button(const std::string& text, float x, float y, float w, float h, sf::Color color, const sf::Font& font);
	void setText(const std::string& text);
	void Update(float mx, float my);
	bool clicked(const sf::Event& event) const;
	void Draw(sf::RenderTarget& target) const;

private:
	sf::Text label;
	sf::RectangleShape shape;
	float x, y, w, h;
	sf::Color c1 = sf::Color::White;
	sf::Color c2;
	int gradient = 255;
};
