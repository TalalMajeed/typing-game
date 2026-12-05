#include "plane.h"
#include "config.h"

namespace {
const sf::Color kSmoke(110, 110, 110, 210);

struct Puff {
	float maxRadius, growth, dx, dy;
};
constexpr Puff kPuffs[5] = {
	{24, 0.6f, 70, 25},
	{16, 0.4f, 45, 35},
	{30, 0.8f, 110, 20},
	{32, 0.8f, 30, 20},
	{16, 0.4f, 90, 10},
};
}

Plane::Plane(float y, const sf::Texture& texture) : y(y), iy(y) {
	render.setTexture(texture, true);
	sf::FloatRect bounds = render.getLocalBounds();
	w = bounds.width;
	h = bounds.height;
	Reset();
}

void Plane::Reset() {
	x = -200;
	y = iy;
	limit = 30;
	speed = 2;
	start = true;
	collision = false;
	timer = 0;
	active = false;
	render.setPosition(x, y);
	render.setColor(sf::Color::White);
	for (auto& puff : smoke) {
		puff.setRadius(0);
		puff.setOrigin(0, 0);
		puff.setFillColor(kSmoke);
	}
}

void Plane::Update() {
	if (!active) {
		return;
	}

	// Slow down while flying in, speed up again when leaving at the end of a level.
	if (start) {
		speed = speed > 0 ? speed + acc : 0;
	}
	else {
		speed = speed < 2 ? speed - acc : 2;
	}

	if (x < limit && !collision) {
		x += speed;
		render.setPosition(x, y);
	}

	if (!collision) {
		return;
	}

	++timer;
	sf::Color color = render.getColor();
	color.a = fadeChannel(color.a, 10, 5);
	render.setColor(color);

	for (std::size_t i = 0; i < smoke.size(); ++i) {
		const Puff& puff = kPuffs[i];
		sf::CircleShape& circle = smoke[i];
		if (circle.getRadius() < puff.maxRadius) {
			circle.setRadius(circle.getRadius() + puff.growth);
		}
		circle.setOrigin(circle.getRadius(), circle.getRadius());
		circle.setPosition(x + puff.dx, y + puff.dy);
		if (timer > 200) {
			sf::Color fill = circle.getFillColor();
			fill.a = fadeChannel(fill.a, 10, 5);
			circle.setFillColor(fill);
			if (fill.a == 0) {
				active = false;
			}
		}
	}
}

void Plane::Draw(sf::RenderTarget& target) const {
	if (!active) {
		return;
	}
	target.draw(render);
	if (collision) {
		for (const auto& puff : smoke) {
			target.draw(puff);
		}
	}
}
