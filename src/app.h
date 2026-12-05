#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <string>
#include <vector>

#include "config.h"
#include "fade.h"
#include "frame.h"
#include "profiles.h"

enum class Screen {
	None,
	Loading,
	Title,
	Help,
	Selection,
	Create,
	Login,
	Scoreboard,
	Game,
	GameOver,
	Quit,
};

struct RunResult {
	int score = 0;
	int wpm = 0;
	int accuracy = 0;
};

// Everything that lives for the whole session.
struct App {
	sf::RenderWindow window;
	sf::Font font;
	sf::Cursor hand;
	sf::Cursor arrow;
	sf::Texture bombTexture;
	sf::Texture planeTexture;

	Frame instructionsTitle, scoreTitle, overTitle, sun, clouds, title, profileTitle,
		createTitle, propertiesTitle, logo1, logo2, logo3, logo4, author, pointer;

	Fade fade{static_cast<float>(WIDTH), static_cast<float>(HEIGHT)};
	std::array<std::vector<std::string>, 4> words; // 3- to 6-letter words
	Profiles profiles;
	int difficulty = 1;
	RunResult lastRun;
	std::mt19937 rng;

	bool init();
	std::string profilesPath() const { return assetPath("users.txt"); }
};

Screen runLoading(App& app);
Screen runTitle(App& app);
Screen runHelp(App& app);
Screen runSelection(App& app);
Screen runCreate(App& app);
Screen runLogin(App& app);
Screen runScoreboard(App& app);
Screen runGameOver(App& app);
Screen runGame(App& app);
