#include "bomb.h"
#include "config.h"

Bomb::Bomb(float y, const sf::Texture& texture, const sf::Font& font)
	: y(y), iy(y),
	t1("", 18, 0, 0, sf::Color::White, false, font),
	t2("", 18, 0, 0, sf::Color::Yellow, false, font) {
	render.setTexture(texture, true);
	sf::FloatRect bounds = render.getLocalBounds();
	w = bounds.width;
	h = bounds.height;
	// Rotate around the centre when the bomb falls away.
	render.setOrigin(w / 2.0f, h / 2.0f);
	Retire();
}

void Bomb::restart(float startX, float speed) {
	x = startX;
	y = iy;
	hspeed = speed;
	vspeed = 0;
	angle = 0;
	complete = false;
	collision = false;
	text2.clear();
	render.setRotation(0);
	render.setColor(sf::Color::White);
	t1.render.setFillColor(sf::Color::White);
	t2.render.setFillColor(sf::Color::Yellow);
	refreshText();
	startw = t1.w;
	t1.y = y + h / 2 - t1.h / 2 - 6;
	t2.y = t1.y;
	place();
}

void Bomb::Reset(const std::string& word, float startX) {
	initial = word;
	text = word;
	active = true;
	restart(startX, 1);
}

void Bomb::Retire() {
	initial.clear();
	text.clear();
	active = false;
	restart(-200, 0);
}

void Bomb::refreshText() {
	t1.Update(text);
	t2.Update(text2);
}

void Bomb::place() {
	render.setPosition(x + w / 2.0f, y + h / 2.0f);
	t1.x = x + w / 2.0f - startw / 2.0f + (startw - t1.w) - 18.0f;
	t2.x = x + w / 2.0f - startw / 2.0f - 17.0f;
	t1.Modify();
	t2.Modify();
}

bool Bomb::Type(char c) {
	if (!targetable() || c != text[0]) {
		return false;
	}
	text.erase(0, 1);
	text2 += c;
	if (text.empty()) {
		complete = true;
		text2.clear();
	}
	refreshText();
	return true;
}

void Bomb::Update() {
	if (!active) {
		return;
	}
	x -= hspeed;

	if (complete) {
		if (vspeed < 3) {
			vspeed += 0.01f;
			angle += 0.002f;
		}
		sf::Color color = render.getColor();
		color.a = fadeChannel(color.a, 2, 2);
		render.setColor(color);
		y += vspeed;
		render.setRotation(render.getRotation() - angle);
	}

	if (collision) {
		sf::Color color = render.getColor();
		color.a = fadeChannel(color.a, 10, 5);
		render.setColor(color);
		for (Text* label : {&t1, &t2}) {
			sf::Color fill = label->render.getFillColor();
			fill.a = fadeChannel(fill.a, 10, 5);
			label->render.setFillColor(fill);
		}
	}

	place();
}

void Bomb::Draw(sf::RenderTarget& target) const {
	if (!active) {
		return;
	}
	target.draw(render);
	target.draw(t1.render);
	target.draw(t2.render);
}
