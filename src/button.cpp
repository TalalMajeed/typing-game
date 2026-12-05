#include "button.h"

#include <algorithm>

Button::Button(const std::string& text, float x, float y, float w, float h, sf::Color color, const sf::Font& font)
	: shape(sf::Vector2f(w, h)), x(x), y(y), w(w), h(h), c2(color) {
	label.setFont(font);
	label.setCharacterSize(22);
	label.setFillColor(c1);
	setText(text);
	shape.setPosition(x, y);
	shape.setFillColor(c2);
	shape.setOutlineColor(c2);
	shape.setOutlineThickness(2);
}

void Button::setText(const std::string& text) {
	label.setString(text);
	sf::FloatRect bounds = label.getLocalBounds();
	label.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
	label.setPosition(x + w / 2.0f, y + h / 2.0f);
}

void Button::Update(float mx, float my) {
	hovered = mx > x && mx < x + w && my > y && my < y + h;
	bool active = hovered || selected;

	// Hovered or selected buttons fade to an outline with coloured text.
	gradient = std::clamp(gradient + (active ? -15 : 15), 0, 255);
	sf::Color fill = shape.getFillColor();
	fill.a = static_cast<std::uint8_t>(gradient);
	shape.setFillColor(fill);

	sf::Color text = label.getFillColor();
	const sf::Color& goal = active ? c2 : c1;
	auto step = [](std::uint8_t value, std::uint8_t target) {
		if (value > target + 15) return static_cast<std::uint8_t>(value - 15);
		if (value + 15 < target) return static_cast<std::uint8_t>(value + 15);
		return value;
	};
	text.r = step(text.r, goal.r);
	text.g = step(text.g, goal.g);
	text.b = step(text.b, goal.b);
	label.setFillColor(text);
}

bool Button::clicked(const sf::Event& event) const {
	return event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && hovered;
}

void Button::Draw(sf::RenderTarget& target) const {
	target.draw(shape);
	target.draw(label);
}
