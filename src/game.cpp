#include <algorithm>

#include "app.h"
#include "bomb.h"
#include "plane.h"
#include "text.h"

namespace {

constexpr int kLanes = 5;
constexpr float kBarStart = 260;
constexpr float kBarEnd = 610; // pointer x at which the level's progress bar is full
constexpr int kIntroFrames = 640;
constexpr int kBlinkFrames = 80;

bool overlaps(const Bomb& b, const Plane& p) {
	return b.x < p.x + p.w && b.x + b.w > p.x && b.y < p.y + p.h && b.y + b.h > p.y;
}

// Correct letters per minute, five letters to a word. Short runs count as a full second.
int wordsPerMinute(int letters, int mistakes, float seconds) {
	int correct = std::max(0, letters - mistakes);
	return static_cast<int>(correct / std::max(seconds, 1.0f) * 60.0f / 5.0f);
}

int accuracyPercent(int letters, int mistakes) {
	if (letters == 0) {
		return 0;
	}
	return std::clamp(100 * (letters - mistakes) / letters, 0, 100);
}

}

Screen runGame(App& app) {
	const std::vector<std::string>& words = app.words[std::clamp(app.difficulty, 1, 4) - 1];

	std::vector<Plane> planes;
	std::vector<Bomb> bombs;
	planes.reserve(kLanes);
	bombs.reserve(kLanes);
	for (int i = 0; i < kLanes; ++i) {
		planes.emplace_back(75.0f + 100 * i, app.planeTexture);
		bombs.emplace_back(80.0f + 100 * i, app.bombTexture, app.font);
	}

	int score = 0;
	int level = 1;
	int mistakes = 0;
	int letters = 0;
	int lives = 3;
	int target = -1; // lane of the bomb being typed
	bool levelRunning = false;
	int introTimer = 0;
	int blinkTimer = 0;
	sf::Time played;
	sf::Clock clock;
	Screen next = Screen::None;

	app.window.setMouseCursor(app.arrow);

	sf::RectangleShape bar(sf::Vector2f(370, 15));
	bar.setFillColor(sf::Color::Transparent);
	bar.setOutlineColor(kInk);
	bar.setOutlineThickness(2);
	bar.setPosition(kBarStart, 26);
	sf::RectangleShape fill(sf::Vector2f(0, 15));
	fill.setFillColor(kProgress);
	fill.setPosition(kBarStart, 26);
	app.pointer.x = kBarStart - 15;
	app.pointer.y = bar.getPosition().y - 10;
	app.pointer.Update();

	Text scoreText("Score: 0", 20, 20, HEIGHT - 50, kInk, false, app.font);
	Text wpmText("WPM: 0", 20, 22, 20, kInk, false, app.font);
	Text accuracyText("Accuracy: 0%", 20, WIDTH / 2, HEIGHT - 50, kInk, true, app.font);
	Text levelText("Level 1", 20, WIDTH - 100, 20, kInk, false, app.font);
	Text progressText("Progress:", 20, 150, 20, kInk, false, app.font);
	Text livesText("Lives: 3", 20, WIDTH - 110, HEIGHT - 50, kInk, false, app.font);
	Text levelTitle("Level 1", 40, WIDTH / 2, HEIGHT / 2 - 40, kInk, true, app.font);

	// A random word whose first letter no other bomb on screen is using, so a
	// typed letter always points at one bomb.
	auto pickWord = [&](int lane) -> const std::string& {
		std::string used;
		for (int j = 0; j < kLanes; ++j) {
			if (j != lane && bombs[j].active && !bombs[j].initial.empty()) {
				used += bombs[j].initial[0];
			}
		}
		auto free = [&](const std::string& w) { return used.find(w[0]) == std::string::npos; };
		std::uniform_int_distribution<std::size_t> any(0, words.size() - 1);
		for (int attempt = 0; attempt < 32; ++attempt) {
			const std::string& word = words[any(app.rng)];
			if (free(word)) {
				return word;
			}
		}
		std::size_t start = any(app.rng);
		for (std::size_t k = 0; k < words.size(); ++k) {
			const std::string& word = words[(start + k) % words.size()];
			if (free(word)) {
				return word;
			}
		}
		return words[start];
	};
	auto spawn = [&](int lane) {
		std::uniform_int_distribution<int> offset(0, 199);
		bombs[lane].finish = false;
		bombs[lane].Reset(pickWord(lane), static_cast<float>(WIDTH + offset(app.rng)));
	};

	while (app.window.isOpen()) {
		app.clouds.x -= 0.5f;
		if (app.clouds.x < -WIDTH * 2) {
			app.clouds.x = 0;
		}
		app.clouds.Update();

		sf::Event event;
		while (app.window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				return Screen::Quit;
			}
			if (event.type != sf::Event::TextEntered || !levelRunning || next != Screen::None) {
				continue;
			}
			sf::Uint32 unicode = event.text.unicode;
			bool anyTargetable = std::any_of(bombs.begin(), bombs.end(), [](const Bomb& b) { return b.targetable(); });
			if (unicode < 32 || unicode >= 127 || !anyTargetable) {
				continue;
			}
			char c = static_cast<char>(unicode);

			// Every key counts once: either a correct letter or a mistake.
			++letters;
			if (target == -1) {
				for (int i = 0; i < kLanes; ++i) {
					if (bombs[i].targetable() && bombs[i].nextLetter() == c) {
						target = i;
						break;
					}
				}
			}
			if (target != -1 && bombs[target].Type(c)) {
				score += 5;
				if (bombs[target].complete) {
					target = -1;
				}
			}
			else {
				++mistakes;
				score = std::max(0, score - 1);
			}
		}

		sf::Time elapsed = clock.restart();
		if (levelRunning) {
			played += elapsed;
		}

		// Level intro: blink the level title, then send in the bombs.
		if (!levelRunning) {
			if (++blinkTimer > kBlinkFrames) {
				levelTitle.display = !levelTitle.display;
				blinkTimer = 0;
			}
			if (++introTimer > kIntroFrames) {
				levelRunning = true;
				for (int i = 0; i < kLanes; ++i) {
					planes[i].active = true;
					spawn(i);
				}
			}
		}

		// The progress bar fills during a level; once full, no new bombs are sent.
		bool barFull = app.pointer.x >= kBarEnd;
		if (levelRunning && !barFull) {
			app.pointer.x += 0.1f;
			fill.setSize(sf::Vector2f(fill.getSize().x + 0.1f, 15));
		}
		if (barFull) {
			for (Bomb& bomb : bombs) {
				bomb.finish = true;
			}
		}
		app.pointer.Update();

		for (int i = 0; i < kLanes; ++i) {
			Bomb& bomb = bombs[i];
			Plane& plane = planes[i];

			// Lane cleared at the end of the level: the plane flies off.
			if (levelRunning && bomb.finish && !bomb.active && plane.start) {
				plane.start = false;
				plane.limit = 1000;
			}

			// Bomb gone (off screen, fallen away or faded out): send a new one or retire it.
			if (bomb.active && (bomb.x < -bomb.w || bomb.y > HEIGHT + 200 || bomb.alpha() == 0)) {
				if (target == i) {
					target = -1;
				}
				if (bomb.finish) {
					bomb.Retire();
				}
				else {
					spawn(i);
				}
			}

			if (bomb.active && plane.active && !bomb.complete && !plane.collision && overlaps(bomb, plane)) {
				plane.collision = true;
				bomb.collision = true;
				bomb.finish = true; // a lane that lost its plane gets no more bombs
				--lives;
				if (target == i) {
					target = -1;
				}
			}

			plane.Update();
			bomb.Update();
		}

		// Every plane has either flown off or been destroyed: next level.
		bool levelOver = levelRunning && std::all_of(planes.begin(), planes.end(), [](const Plane& p) {
			return p.x > WIDTH || (!p.active && p.collision);
		});
		if (levelOver) {
			levelRunning = false;
			++level;
			levelTitle.Update("Level " + std::to_string(level));
			levelTitle.display = true;
			introTimer = 0;
			blinkTimer = 0;
			app.pointer.x = kBarStart - 15;
			fill.setSize(sf::Vector2f(0, 15));
			target = -1;
			for (int i = 0; i < kLanes; ++i) {
				planes[i].Reset();
				bombs[i].Retire();
			}
		}

		int wpm = wordsPerMinute(letters, mistakes, played.asSeconds());
		int accuracy = accuracyPercent(letters, mistakes);

		if (lives <= 0 && next == Screen::None) {
			app.lastRun = {score, wpm, accuracy};
			if (Profile* profile = app.profiles.current()) {
				profile->wpm = std::max(profile->wpm, wpm);
				profile->highScore = std::max(profile->highScore, score);
				app.profiles.save(app.profilesPath());
			}
			next = Screen::GameOver;
		}

		wpmText.Update("WPM: " + std::to_string(wpm));
		levelText.Update("Level " + std::to_string(level));
		scoreText.Update("Score: " + std::to_string(score));
		livesText.Update("Lives: " + std::to_string(std::max(lives, 0)));
		accuracyText.Update("Accuracy: " + std::to_string(accuracy) + "%");

		app.window.clear(kSky);
		app.window.draw(app.sun.render);
		app.window.draw(app.clouds.render);
		for (const Text* text : {&scoreText, &wpmText, &accuracyText, &progressText, &levelText, &livesText}) {
			app.window.draw(text->render);
		}
		app.window.draw(bar);
		app.window.draw(fill);
		app.window.draw(app.pointer.render);
		if (!levelRunning && levelTitle.display) {
			app.window.draw(levelTitle.render);
		}
		for (int i = 0; i < kLanes; ++i) {
			planes[i].Draw(app.window);
			bombs[i].Draw(app.window);
		}

		bool leave = false;
		if (next == Screen::None) {
			app.fade.fadeOut(app.window);
		}
		else {
			leave = app.fade.fadeIn(app.window);
		}
		app.window.display();
		if (leave) {
			return next;
		}
	}
	return Screen::Quit;
}
