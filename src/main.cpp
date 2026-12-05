#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>

#include "app.h"

namespace {
bool loadWords(const std::string& file, std::vector<std::string>& out) {
	std::ifstream in(assetPath(file));
	std::string word;
	while (in >> word) {
		out.push_back(word);
	}
	if (out.empty()) {
		std::cerr << "No words found in " << assetPath(file) << std::endl;
		return false;
	}
	return true;
}
}

bool App::init() {
	window.create(sf::VideoMode(WIDTH, HEIGHT), "Typing Game", sf::Style::Close);
	window.setFramerateLimit(120);

	if (!font.loadFromFile(assetPath("font.ttf"))) {
		std::cerr << "Could not load the font. Start the game from the project folder." << std::endl;
		return false;
	}
	hand.loadFromSystem(sf::Cursor::Hand);
	arrow.loadFromSystem(sf::Cursor::Arrow);

	struct Image {
		Frame& frame;
		const char* file;
		float x, y;
	};
	const Image images[] = {
		{instructionsTitle, "instructions.png", 0, 0},
		{scoreTitle, "scoreboard.png", 0, 0},
		{overTitle, "gameover.png", 0, 0},
		{sun, "sun.png", WIDTH - 120, 50},
		{clouds, "clouds.png", 0, 0},
		{title, "title.png", 0, 0},
		{profileTitle, "profile.png", 0, 0},
		{createTitle, "create.png", 0, 0},
		{propertiesTitle, "properties.png", 0, 0},
		{logo1, "logo1.png", WIDTH - 60, HEIGHT - 65},
		{logo2, "logo2.png", WIDTH - 120, HEIGHT - 65},
		{logo3, "logo3.png", WIDTH - 180, HEIGHT - 65},
		{logo4, "logo4.png", WIDTH - 240, HEIGHT - 65},
		{author, "copyright.png", 20, HEIGHT - 45},
		{pointer, "pointer.png", 0, 0},
	};
	bool allLoaded = bombTexture.loadFromFile(assetPath("bomb.png"));
	allLoaded = planeTexture.loadFromFile(assetPath("plane.png")) && allLoaded;
	for (const Image& image : images) {
		allLoaded = image.frame.load(assetPath(image.file), image.x, image.y) && allLoaded;
	}
	if (!allLoaded) {
		std::cerr << "Some images are missing; the game will run without them." << std::endl;
	}

	for (int i = 0; i < 4; ++i) {
		if (!loadWords("letters" + std::to_string(i + 3) + ".txt", words[i])) {
			return false;
		}
	}

	profiles.load(profilesPath());

	std::random_device device;
	rng.seed(device() ^ static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()));
	return true;
}

int main() {
	auto app = std::make_unique<App>();
	if (!app->init()) {
		return EXIT_FAILURE;
	}

	// Each screen runs until the player leaves it and returns the next one.
	Screen screen = Screen::Loading;
	while (screen != Screen::Quit) {
		switch (screen) {
		case Screen::Loading: screen = runLoading(*app); break;
		case Screen::Title: screen = runTitle(*app); break;
		case Screen::Help: screen = runHelp(*app); break;
		case Screen::Selection: screen = runSelection(*app); break;
		case Screen::Create: screen = runCreate(*app); break;
		case Screen::Login: screen = runLogin(*app); break;
		case Screen::Scoreboard: screen = runScoreboard(*app); break;
		case Screen::Game: screen = runGame(*app); break;
		case Screen::GameOver: screen = runGameOver(*app); break;
		default: screen = Screen::Quit; break;
		}
	}

	app->profiles.save(app->profilesPath());
	app->window.close();
	return EXIT_SUCCESS;
}
