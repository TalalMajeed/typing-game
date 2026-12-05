#include "input.h"

Input::Input(const std::string& placeholder, float x, float y, float w, float h, std::size_t max, sf::Color color, const sf::Font& font, bool masked)
	: shape(sf::Vector2f(w, h)), cursor(sf::Vector2f(2, 34)), x(x), y(y), w(w), h(h), max(max), masked(masked) {
	hint.setFont(font);
	hint.setString(placeholder);
	hint.setCharacterSize(22);
	hint.setFillColor(sf::Color(color.r, color.g, color.b, 160));
	sf::FloatRect bounds = hint.getLocalBounds();
	hint.setOrigin(0, bounds.top + bounds.height / 2.0f);
	hint.setPosition(x + 20, y + h / 2.0f);

	label.setFont(font);
	label.setCharacterSize(22);
	label.setFillColor(color);
	label.setOrigin(0, bounds.top + bounds.height / 2.0f);
	label.setPosition(x + 20, y + h / 2.0f);

	shape.setPosition(x, y);
	shape.setFillColor(sf::Color::Transparent);
	shape.setOutlineColor(color);
	shape.setOutlineThickness(2);

	cursor.setOrigin(0, 17);
	cursor.setFillColor(color);
	refresh();
}

void Input::refresh() {
	label.setString(masked ? std::string(text.size(), '*') : text);
	cursor.setPosition(x + 20 + label.getLocalBounds().width + 2, y + h / 2.0f);
}

void Input::Reset() {
	text.clear();
	focused = false;
	hovered = false;
	refresh();
}

void Input::Update(float mx, float my) {
	hovered = mx > x && mx < x + w && my > y && my < y + h;
}

void Input::Event(const sf::Event& event) {
	if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
		focused = hovered;
		timer = 0;
		cursorVisible = true;
	}
	if (!focused || event.type != sf::Event::TextEntered) {
		return;
	}
	sf::Uint32 c = event.text.unicode;
	if (c == 8) {
		if (!text.empty()) {
			text.pop_back();
		}
	}
	else if (c >= 32 && c < 127 && c != ',' && text.size() < max) {
		text += static_cast<char>(c);
	}
	refresh();
}

void Input::Draw(sf::RenderTarget& target) {
	target.draw(shape);
	target.draw(label);
	if (focused) {
		if (++timer > 70) {
			timer = 0;
			cursorVisible = !cursorVisible;
		}
		if (cursorVisible) {
			target.draw(cursor);
		}
	}
	if (text.empty() && !focused) {
		target.draw(hint);
	}
}
