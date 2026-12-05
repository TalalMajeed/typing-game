#include <algorithm>
#include <functional>
#include <numeric>

#include "app.h"
#include "button.h"
#include "input.h"
#include "text.h"

namespace {

struct Menu {
	std::vector<Button*> buttons;
	std::vector<Input*> inputs;
	// Returns the screen to go to, or Screen::None to stay.
	std::function<Screen(const sf::Event&)> onEvent;
	// Drawn over the clouds, under the buttons.
	std::function<void(sf::RenderTarget&)> draw;
	// Drawn over the fade.
	std::function<void(sf::RenderTarget&)> overlay;
};

void scrollClouds(App& app) {
	app.clouds.x -= 0.5f;
	if (app.clouds.x < -WIDTH * 2) {
		app.clouds.x = 0;
	}
	app.clouds.Update();
}

void centreTitle(Frame& frame, float y) {
	frame.x = static_cast<float>(WIDTH / 2 - frame.w / 2);
	frame.y = y;
	frame.Update();
}

// Runs one menu screen: scrolling sky, buttons, text fields and the fades.
Screen runMenu(App& app, const Menu& menu) {
	Screen target = Screen::None;
	app.clouds.setOpacity(200);

	while (app.window.isOpen()) {
		sf::Event event;
		while (app.window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				return Screen::Quit;
			}
			if (target != Screen::None) {
				continue; // already leaving
			}
			for (Input* input : menu.inputs) {
				input->Event(event);
			}
			if (menu.onEvent) {
				target = menu.onEvent(event);
				if (target == Screen::Quit) {
					return target;
				}
			}
		}

		scrollClouds(app);
		sf::Vector2i mouse = sf::Mouse::getPosition(app.window);
		bool hovering = false;
		for (Button* button : menu.buttons) {
			button->Update(static_cast<float>(mouse.x), static_cast<float>(mouse.y));
			hovering |= button->hovered;
		}
		for (Input* input : menu.inputs) {
			input->Update(static_cast<float>(mouse.x), static_cast<float>(mouse.y));
			hovering |= input->hovered;
		}
		app.window.setMouseCursor(hovering ? app.hand : app.arrow);

		app.window.clear(kSky);
		app.window.draw(app.clouds.render);
		if (menu.draw) {
			menu.draw(app.window);
		}
		for (Button* button : menu.buttons) {
			button->Draw(app.window);
		}
		for (Input* input : menu.inputs) {
			input->Draw(app.window);
		}

		bool leave = false;
		if (target == Screen::None) {
			app.fade.fadeOut(app.window);
		}
		else {
			leave = app.fade.fadeIn(app.window);
		}
		if (menu.overlay) {
			menu.overlay(app.window);
		}
		app.window.display();

		if (leave) {
			return target;
		}
	}
	return Screen::Quit;
}

// The Back / action pair at the bottom of the profile, help, score and game over screens.
struct FooterButtons {
	Button back;
	Button action;
	FooterButtons(App& app, const std::string& label)
		: back("Back", WIDTH / 2 - 90 - 112, HEIGHT - 140, 180, 60, kAccent, app.font),
		action(label, WIDTH / 2 - 90 + 110, HEIGHT - 140, 180, 60, kAccent, app.font) {}
};

Screen playOrCreate(const App& app) {
	return app.profiles.empty() ? Screen::Create : Screen::Selection;
}

}

Screen runLoading(App& app) {
	sf::RectangleShape bar(sf::Vector2f(WIDTH - 500, 15));
	sf::RectangleShape loading(sf::Vector2f(10, 15));
	bar.setPosition(250, HEIGHT / 2 + 16 / 2 + 50);
	bar.setFillColor(sf::Color::Transparent);
	bar.setOutlineColor(kAccent);
	bar.setOutlineThickness(2);
	loading.setPosition(250, bar.getPosition().y);
	loading.setFillColor(kProgress);
	app.pointer.y = bar.getPosition().y - 10;
	app.pointer.x = 235;
	app.title.x = static_cast<float>(WIDTH / 2 - app.title.w / 2);
	app.title.y = static_cast<float>(HEIGHT / 2 - app.title.h / 2 - 50);
	app.title.Update();

	bool revealed = false;
	while (app.window.isOpen()) {
		sf::Event event;
		while (app.window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				return Screen::Quit;
			}
		}

		bool loaded = app.pointer.x >= WIDTH - 270;
		if (app.fade.alpha() < 200 && !loaded) {
			app.pointer.x += 0.75f;
			loading.setSize(sf::Vector2f(loading.getSize().x + 0.75f, 15));
		}
		app.pointer.Update();

		app.window.clear(kSky);
		app.window.draw(bar);
		app.window.draw(loading);
		app.window.draw(app.pointer.render);
		app.window.draw(app.title.render);

		bool leave = false;
		if (!revealed) {
			revealed = app.fade.fadeOut(app.window);
		}
		else if (loaded) {
			leave = app.fade.fadeIn(app.window);
		}
		app.window.display();
		if (leave) {
			return Screen::Title;
		}
	}
	return Screen::Quit;
}

Screen runTitle(App& app) {
	centreTitle(app.title, 120);

	Button play("Play!", WIDTH / 2 - 110, 270, 220, 60, kAccent, app.font);
	Button quit("Quit!", WIDTH / 2 - 110, 360, 220, 60, kAccent, app.font);
	Button help("?", WIDTH / 2 - 110 - 70, 370, 50, 50, kAccent, app.font);
	Text version("VER 6.0.1", 25, WIDTH / 2 + 200, 90, sf::Color::White, true, app.font);
	version.r = 10;
	version.Modify();

	Menu menu;
	menu.buttons = {&play, &quit, &help};
	menu.onEvent = [&](const sf::Event& e) {
		if (play.clicked(e)) return playOrCreate(app);
		if (quit.clicked(e)) return Screen::Quit;
		if (help.clicked(e)) return Screen::Help;
		return Screen::None;
	};
	menu.draw = [&](sf::RenderTarget& t) {
		t.draw(app.title.render);
		t.draw(version.render);
		t.draw(app.logo1.render);
		t.draw(app.logo2.render);
		t.draw(app.logo3.render);
		t.draw(app.logo4.render);
	};
	menu.overlay = [&](sf::RenderTarget& t) { t.draw(app.author.render); };
	return runMenu(app, menu);
}

Screen runHelp(App& app) {
	centreTitle(app.instructionsTitle, 80);
	FooterButtons footer(app, "Play");

	const char* lines[] = {
		"Welcome to Typing Game!",
		"This Game contains an Interactive UI to improve typing speed",
		"Avoid Bombs and Protect the planes to proceed",
		"Type words to destroy the Bombs",
		"Type as many words as possible! Made By Talal!",
	};
	std::vector<Text> text;
	for (int i = 0; i < 5; ++i) {
		text.emplace_back(lines[i], 20, WIDTH / 2, 180 + 50 * i, kInk, true, app.font);
	}

	Menu menu;
	menu.buttons = {&footer.back, &footer.action};
	menu.onEvent = [&](const sf::Event& e) {
		if (footer.back.clicked(e)) return Screen::Title;
		if (footer.action.clicked(e)) return playOrCreate(app);
		return Screen::None;
	};
	menu.draw = [&](sf::RenderTarget& t) {
		t.draw(app.instructionsTitle.render);
		for (const Text& line : text) {
			t.draw(line.render);
		}
	};
	return runMenu(app, menu);
}

Screen runSelection(App& app) {
	centreTitle(app.propertiesTitle, 80);

	sf::RectangleShape cover(sf::Vector2f(269, 45));
	cover.setFillColor(sf::Color::Transparent);
	cover.setOutlineThickness(2);
	cover.setOutlineColor(kAccent);
	cover.setPosition(195, 215);

	Text name("Profile:", 25, 0, 220, sf::Color::Black, true, app.font);
	name.x = 40 + name.w / 2;
	name.Modify();
	Text difficultyLabel("Difficulty:", 25, 0, 340, sf::Color::Black, true, app.font);
	difficultyLabel.x = 40 + difficultyLabel.w / 2;
	difficultyLabel.Modify();
	const Profile* profile = app.profiles.current();
	Text profileName(profile ? profile->name : "Guest", 25, 0, 220, sf::Color::Black, true, app.font);
	profileName.x = 220 + profileName.w / 2;
	profileName.Modify();

	Button back("Back", WIDTH / 2 - 110 - 250, HEIGHT - 100, 220, 60, kAccent, app.font);
	Button play("Play!", WIDTH / 2 - 110 + 250, HEIGHT - 100, 220, 60, kAccent, app.font);
	Button scores("Scores", WIDTH / 2 - 110, HEIGHT - 100, 220, 60, kAccent, app.font);
	Button create("Create", 637, 215, 120, 45, kAccent, app.font);
	Button change("Change", 489, 215, 120, 45, kAccent, app.font);
	Button levels[4] = {
		Button("Easy", 195, 330, 120, 45, kAccent, app.font),
		Button("Medium", 343, 330, 120, 45, kAccent, app.font),
		Button("Hard", 489, 330, 120, 45, kAccent, app.font),
		Button("Insane", 637, 330, 120, 45, kAccent, app.font),
	};
	auto select = [&](int difficulty) {
		app.difficulty = difficulty;
		for (int i = 0; i < 4; ++i) {
			levels[i].selected = (i + 1 == difficulty);
		}
	};
	select(app.difficulty);

	Menu menu;
	menu.buttons = {&levels[0], &levels[1], &levels[2], &levels[3], &play, &back, &scores, &create, &change};
	menu.onEvent = [&](const sf::Event& e) {
		// Playing needs a profile to record the score against.
		if (play.clicked(e)) return profile ? Screen::Game : Screen::Create;
		if (back.clicked(e)) return Screen::Title;
		if (scores.clicked(e)) return Screen::Scoreboard;
		if (change.clicked(e)) return Screen::Login;
		if (create.clicked(e)) return Screen::Create;
		for (int i = 0; i < 4; ++i) {
			if (levels[i].clicked(e)) {
				select(i + 1);
			}
		}
		return Screen::None;
	};
	menu.draw = [&](sf::RenderTarget& t) {
		t.draw(app.propertiesTitle.render);
		t.draw(name.render);
		t.draw(profileName.render);
		t.draw(difficultyLabel.render);
		t.draw(cover);
	};
	return runMenu(app, menu);
}

namespace {

// Shared by the create and change-profile screens.
Screen runProfileForm(App& app, Frame& heading, const std::string& action, bool creating) {
	centreTitle(heading, 80);
	FooterButtons footer(app, action);
	Input username("Username", WIDTH / 2 - 200, 230, 400, 60, 15, kAccent, app.font);
	Input password("Password", WIDTH / 2 - 200, 330, 400, 60, 15, kAccent, app.font, true);
	Text warning("", 20, WIDTH / 2, 410, kWarning, true, app.font);

	Menu menu;
	menu.buttons = {&footer.back, &footer.action};
	menu.inputs = {&username, &password};
	menu.onEvent = [&](const sf::Event& e) {
		if (footer.back.clicked(e)) {
			return app.profiles.empty() ? Screen::Title : Screen::Selection;
		}
		if (!footer.action.clicked(e)) {
			return Screen::None;
		}
		if (username.value().empty() || password.value().empty()) {
			warning.Update("Please fill in all fields!");
			return Screen::None;
		}
		if (creating) {
			if (app.profiles.exists(username.value())) {
				warning.Update("Username already exists!");
				return Screen::None;
			}
			app.profiles.add(username.value(), password.value());
		}
		else {
			int index = app.profiles.find(username.value(), password.value());
			if (index < 0) {
				warning.Update("Username or password is incorrect!");
				return Screen::None;
			}
			app.profiles.active = index;
		}
		app.profiles.save(app.profilesPath());
		return Screen::Selection;
	};
	menu.draw = [&](sf::RenderTarget& t) {
		t.draw(heading.render);
		t.draw(warning.render);
	};
	return runMenu(app, menu);
}

}

Screen runCreate(App& app) {
	return runProfileForm(app, app.createTitle, "Create", true);
}

Screen runLogin(App& app) {
	return runProfileForm(app, app.profileTitle, "Change", false);
}

Screen runScoreboard(App& app) {
	centreTitle(app.scoreTitle, 80);
	FooterButtons footer(app, "Play");

	// Top five by high score.
	const auto& list = app.profiles.list;
	std::vector<std::size_t> order(list.size());
	std::iota(order.begin(), order.end(), 0);
	std::stable_sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
		return list[a].highScore > list[b].highScore;
	});
	std::vector<Text> rows;
	for (std::size_t i = 0; i < order.size() && i < 5; ++i) {
		const Profile& p = list[order[i]];
		rows.emplace_back(p.name + " - " + std::to_string(p.highScore), 25, WIDTH / 2, 180 + 50 * static_cast<float>(i), kInk, true, app.font);
	}

	Menu menu;
	menu.buttons = {&footer.back, &footer.action};
	menu.onEvent = [&](const sf::Event& e) {
		if (footer.back.clicked(e)) return Screen::Selection;
		if (footer.action.clicked(e)) return app.profiles.current() ? Screen::Game : Screen::Create;
		return Screen::None;
	};
	menu.draw = [&](sf::RenderTarget& t) {
		t.draw(app.scoreTitle.render);
		for (const Text& row : rows) {
			t.draw(row.render);
		}
	};
	return runMenu(app, menu);
}

Screen runGameOver(App& app) {
	centreTitle(app.overTitle, 80);
	FooterButtons footer(app, "Play");

	Text accuracy("Your Accuracy: " + std::to_string(app.lastRun.accuracy) + "%", 30, WIDTH / 2, 200, kInk, true, app.font);
	Text score("Your Score: " + std::to_string(app.lastRun.score), 30, WIDTH / 2, 280, kInk, true, app.font);
	Text wpm("Your WPM: " + std::to_string(app.lastRun.wpm), 30, WIDTH / 2, 360, kInk, true, app.font);

	Menu menu;
	menu.buttons = {&footer.back, &footer.action};
	menu.onEvent = [&](const sf::Event& e) {
		if (footer.back.clicked(e)) return Screen::Selection;
		if (footer.action.clicked(e)) return Screen::Game;
		return Screen::None;
	};
	menu.draw = [&](sf::RenderTarget& t) {
		t.draw(app.overTitle.render);
		t.draw(score.render);
		t.draw(accuracy.render);
		t.draw(wpm.render);
	};
	return runMenu(app, menu);
}
