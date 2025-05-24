//Importing All Libraries & Headers
#include <SFML/Graphics.hpp>
#include <fstream>
#include <vector>
#include <sstream>
#include "button.h"
#include "input.h"
#include "fade.h"
#include "text.h"
#include "frame.h"
#include "plane.h"
#include "bomb.h"

//Setting Screen Width & Height
int WIDTH = 800;
int HEIGHT = 600;

//Creating Game Objects
sf::Font font;
Fade* f;
sf::Cursor hand;
sf::Cursor arrow;
sf::Texture *BombTexture;
sf::Texture *PlaneTexture;

//Creating Vectors to store Words
std::vector<std::string> words3;
std::vector<std::string> words4;
std::vector<std::string> words5;
std::vector<std::string> words6;

//Creating Main Window
sf::RenderWindow* window;

//Loading Assets & Game Objects
Frame instructionsTitle("Assets\\instructions.png", WIDTH - 120, 50, true);
Frame scoreTitle("Assets\\scoreboard.png", WIDTH - 120, 50, true);
Frame overTitle("Assets\\gameover.png", WIDTH - 120, 50, true);
Frame sun("Assets\\sun.png", WIDTH - 120, 50, true);
Frame clouds("Assets\\clouds.png",0, 0,true);
Frame title("Assets\\title.png", 0, 0, true);
Frame profileTitle("Assets\\profile.png", 0, 0, true);
Frame createTitle("Assets\\create.png", 0, 0, true);
Frame propertiesTitle("Assets\\properties.png", 0, 0, true);
Frame logo1("Assets\\logo1.png", WIDTH - 60, HEIGHT - 65, true);
Frame logo2("Assets\\logo2.png", WIDTH - 120, HEIGHT - 65, true);
Frame logo3("Assets\\logo3.png", WIDTH - 180, HEIGHT - 65, true);
Frame logo4("Assets\\logo4.png", WIDTH - 240, HEIGHT - 65, true);
Frame author("Assets\\copyright.png", 20, HEIGHT - 45, true);
Frame pointer("Assets\\pointer.png", 0, 0, true);
Text *version, *selectionName, *selectionDifficulty, *selectionData, *registerWarning;
Button * playButton, * quitButton, * helpButton, * playSelected, * backSelected, * difficulty1, * difficulty2, * difficulty3, * difficulty4, *scoreButton, *createButton, *changeButton;
Button * backRegister, *createRegister;
Input * UsernameInput, * PasswordInput;
Text *level_title, * level, * wpm, * accuracy, * score, * progress, * lives;;

//Defining Functions for Different Screens
void titleScreen();
void LoadingScreen();
void SelectionScreen();
void ChangeScreen();
void CloseGame();
void CreateScreen();
void Game();
void GameOver();
void CloseGame();
void Scoreboard();
void HelpScreen();

//Creating Vectors to Store Bombs & Planes
std::vector<Plane*> planes;
std::vector<Bomb*> bombs;


//Global Variables to store User Data
int activeUser;
int difficulty;
int currentScore = 0;
int currentWPM = 0;
int currentAccuracy = 0;

std::vector<std::string> users;
std::vector<std::string> passwords;
std::vector<int> wpms;
std::vector<int> highScores;

int main() {
	//Initializing the window
	window = new sf::RenderWindow(sf::VideoMode(WIDTH, HEIGHT), "Typing Game", sf::Style::Close);
	window->clear(sf::Color::Black);
	
	//Loading Font
	font.loadFromFile("Assets\\font.ttf");
	hand.loadFromSystem(sf::Cursor::Hand);
	arrow.loadFromSystem(sf::Cursor::Arrow);

	//Initializing Buttons & Input Handlers
	playButton = new Button("Play!", WIDTH / 2 - 220 / 2, 270, 220, 60, sf::Color(40, 59, 144), &font);
	quitButton = new Button("Quit!", WIDTH / 2 - 220 / 2, 360, 220, 60, sf::Color(40, 59, 144), &font);
	helpButton = new Button("?", WIDTH / 2 - 220 / 2 - 70, 370, 50, 50, sf::Color(40, 59, 144), &font);
	backSelected = new Button("Back", WIDTH / 2 - 220 / 2 - 250, HEIGHT - 100, 220, 60, sf::Color(40, 59, 144), &font);
	playSelected = new Button("Play!", WIDTH / 2 - 220 / 2 + 250, HEIGHT - 100, 220, 60, sf::Color(40, 59, 144), &font);
	scoreButton = new Button("Scores", WIDTH / 2 - 220 / 2, HEIGHT - 100, 220, 60, sf::Color(40, 59, 144), &font);
	backRegister = new Button("Back", WIDTH / 2 - 180 / 2 - 112, HEIGHT - 140, 180, 60, sf::Color(40, 59, 144), &font);
	createRegister = new Button("Create", WIDTH / 2 - 180 / 2 + 110, HEIGHT - 140, 180, 60, sf::Color(40, 59, 144), &font);
	UsernameInput = new Input("Username", WIDTH / 2 - 400 / 2, 230, 400, 60,15, sf::Color(40, 59, 144), &font);
	PasswordInput = new Input("Password", WIDTH / 2 - 400 / 2, 330, 400, 60,15, sf::Color(40, 59, 144), &font);
	difficulty1 = new Button("Easy", 195, 330, 120, 45, sf::Color(40, 59, 144), &font);
	difficulty2 = new Button("Medium", 343, 330, 120, 45, sf::Color(40, 59, 144), &font);
	difficulty3 = new Button("Hard", 489, 330, 120, 45, sf::Color(40, 59, 144), &font);
	difficulty4 = new Button("Insane", 637, 330, 120, 45, sf::Color(40, 59, 144), &font);
	createButton = new Button("Create", 637, 215, 120, 45, sf::Color(40, 59, 144), &font);
	changeButton = new Button("Change", 489, 215, 120, 45, sf::Color(40, 59, 144), &font);

	//Loading Textures for Bomb & Planes
	BombTexture = new sf::Texture();
	BombTexture->loadFromFile("Assets\\bomb.png");
	PlaneTexture = new sf::Texture();
	PlaneTexture->loadFromFile("Assets\\plane.png");

	//Setting Default Difficulty to Easy
	difficulty1->Selection = 1;
	difficulty = 1;


	//Setting Default Values for Version and Profile
	version = new Text("VER 6.0.1", 25, WIDTH / 2 + 200, 90, sf::Color::White, true, &font);
	selectionName = new Text("Profile:", 25, 0, 220, sf::Color::Black, true, &font);
	selectionData = new Text("Guest", 25, 0, 220, sf::Color::Black, true, &font);
	selectionDifficulty = new Text("Difficulty:", 25, 0, 340, sf::Color::Black, true, &font);
	registerWarning = new Text("Username already exists!", 20, WIDTH/2, 410, sf::Color(235, 52, 88), true, &font);
	version->r = 10;
	version->Modify();

	//Creating new fade object
	f = new Fade(0, 0, WIDTH, HEIGHT);

	//Loading the User Data
	std::ifstream inputFile("Assets\\users.txt");
	if (inputFile.is_open()) {
		std::string line;
		while (std::getline(inputFile, line, '\n')) {
			std::istringstream iss(line);
			std::string user, password, wpm, highScore,check;
			if (std::getline(iss, user, ',') &&
				std::getline(iss, password, ',') &&
				std::getline(iss, wpm, ',') &&
				std::getline(iss, highScore, ',') &&
				std::getline(iss, check, ',')) {
				if (check == "1")
					//Setting the active User
					activeUser = users.size();

				//Saving User Data in four different vectors
				users.push_back(user);
				passwords.push_back(password);
				wpms.push_back(std::stoi(wpm));
				highScores.push_back(std::stoi(highScore));

			}
		}
	}
	else {
		//If file not found, create a new file
		std::ofstream outputFile("Assets\\users.txt");
		outputFile.close();
	}
	std::string line;

	//Loading Different Letter Files
	std::ifstream file3("Assets\\letters3.txt");
	std::ifstream file4("Assets\\letters4.txt");
	std::ifstream file5("Assets\\letters5.txt");
	std::ifstream file6("Assets\\letters6.txt");

	//Checking if all files are correctly placed
	if (!file3.is_open()) {
		return EXIT_FAILURE;
	}
	if (!file4.is_open()) {
		return EXIT_FAILURE;
	}
	if (!file5.is_open()) {
		return EXIT_FAILURE;
	}
	if (!file6.is_open()) {
		return EXIT_FAILURE;
	}

	//Loading all File Words in Different Vectors
	while (std::getline(file3, line)) {
		std::istringstream iss(line);
		std::string word;
		while (iss >> word) {
			words3.push_back(word);
		}
	}
	file3.close();
	while (std::getline(file4, line)) {
		std::istringstream iss(line);
		std::string word;
		while (iss >> word) {
			words4.push_back(word);
		}
	}
	file4.close();
	while (std::getline(file5, line)) {
		std::istringstream iss(line);
		std::string word;
		while (iss >> word) {
			words5.push_back(word);
		}
	}
	file5.close();
	while (std::getline(file6, line)) {
		std::istringstream iss(line);
		std::string word;
		while (iss >> word) {
			words6.push_back(word);
		}
	}
	file6.close();

	//Setting Score / WPM & Other Game variables
	
	score = new Text("Score: 0", 20, 20, HEIGHT - 50, sf::Color(60, 60, 60), false, &font);
	wpm = new Text("WPM: 0", 20, 22, 20, sf::Color(60, 60, 60), false, &font);
	accuracy = new Text("Accuracy: 0%", 20, WIDTH / 2, HEIGHT - 50, sf::Color(60, 60, 60), true, &font);
	level = new Text("Level: 1", 20, WIDTH - 100, 20, sf::Color(60, 60, 60), false, &font);
	progress = new Text("Progress:", 20, 150, 20, sf::Color(60,60,60), false, &font);
	lives = new Text("Lives: 3", 20, WIDTH - 110, HEIGHT - 50, sf::Color(60, 60, 60), false, &font);
	level_title = new Text("Level 1", 40, WIDTH / 2, HEIGHT / 2 - 40, sf::Color(60, 60, 60), true, &font);


	//Creating 5 Planes
	planes.push_back(new Plane(75, WIDTH, HEIGHT, true, PlaneTexture));
	planes.push_back(new Plane(175, WIDTH, HEIGHT, true, PlaneTexture));
	planes.push_back(new Plane(275, WIDTH, HEIGHT, true, PlaneTexture));
	planes.push_back(new Plane(375, WIDTH, HEIGHT, true, PlaneTexture));
	planes.push_back(new Plane(475, WIDTH, HEIGHT, true, PlaneTexture));

	//Creating 5 Bombs
	bombs.push_back(new Bomb("", WIDTH, HEIGHT, 80, true, BombTexture, &font));
	bombs.push_back(new Bomb("", WIDTH, HEIGHT, 180, true, BombTexture, &font));
	bombs.push_back(new Bomb("", WIDTH, HEIGHT, 280, true, BombTexture, &font));
	bombs.push_back(new Bomb("", WIDTH, HEIGHT, 380, true, BombTexture, &font));
	bombs.push_back(new Bomb("", WIDTH, HEIGHT, 480, true, BombTexture, &font));

	//Setting the Window Framerate Limit to 120
	window->setFramerateLimit(120);

	//Starting the Loading Screen
	LoadingScreen();
	return 0;
}

void GameOver() {
	int end = 0;
	sf::Vector2i mouse;
	void (*next)() = NULL;

	overTitle.x = WIDTH / 2 - overTitle.w / 2;
	overTitle.y = 80;
	overTitle.Update();

	createRegister->label->setString("  Play");

	clouds.render.setColor(sf::Color(255, 255, 255, 200));

	Text overAccuracy("Your Accuracy: " + std::to_string(currentAccuracy) + "%", 30, WIDTH / 2, 200, sf::Color(60, 60, 60), true, &font);
	Text overScore("Your Score: " + std::to_string(currentScore), 30, WIDTH/2, 280, sf::Color(60, 60, 60), true, &font);
	Text overWPM("Your WPM: " + std::to_string(currentWPM), 30, WIDTH / 2, 360, sf::Color(60, 60, 60), true, &font);

	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (backRegister->Event(event)) {
				next = SelectionScreen;
				f->display = 1;
				end = 1;
			};
			if (createRegister->Event(event)) {
				next = Game;
				f->display = 1;
				end = 1;
			};
		}


		mouse = sf::Mouse::getPosition(*window);
		clouds.Update();

		if (createRegister->hovered || backRegister->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);


		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		if (createRegister->hovered || backRegister->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);

		clouds.Update();




		window->clear(sf::Color(120, 182, 230));
		window->draw(clouds.render);
		window->draw(overTitle.render);
		window->draw(overScore.render);
		window->draw(overAccuracy.render);
		window->draw(overWPM.render);
		createRegister->Draw(window);
		backRegister->Draw(window);
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}
		window->display();

	}
	CloseGame();
}

void Scoreboard() {
	int end = 0;
	sf::Vector2i mouse;
	void (*next)() = NULL;

	scoreTitle.x = WIDTH / 2 - scoreTitle.w / 2;
	scoreTitle.y = 80;
	scoreTitle.Update();
	std::vector<Text*> userScores;

	int limit = users.size();
	std::cout << users.size() << std::endl;

	createRegister->label->setString("  Play");
	int y = 180;

	for (int i = 0; i < limit; i++) {
		userScores.push_back(new Text(users[i] + " - " + std::to_string(highScores[i]), 25, WIDTH/2, y, sf::Color(60, 60, 60), true, &font));
		y += 50;
	}
	clouds.render.setColor(sf::Color(255, 255, 255, 200));

	if (limit > 5) {
		limit = 5;
	}

	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (backRegister->Event(event)) {
				next = SelectionScreen;
				f->display = 1;
				end = 1;
			};
			if (createRegister->Event(event)) {
				next = Game;
				f->display = 1;
				end = 1;
			};
		}


		mouse = sf::Mouse::getPosition(*window);
		clouds.Update();

		if (createRegister->hovered || backRegister->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);


		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		if (createRegister->hovered || backRegister->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);

		clouds.Update();




		window->clear(sf::Color(120, 182, 230));
		window->draw(clouds.render);
		window->draw(scoreTitle.render);
		for (int i = 0; i < limit; i++) {
			window->draw(userScores[i]->render);
		}
		createRegister->Draw(window);
		backRegister->Draw(window);
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}
		window->display();

	}
	CloseGame();
}

void HelpScreen() {
	int end = 0;
	sf::Vector2i mouse;
	void (*next)() = NULL;

	instructionsTitle.x = WIDTH / 2 - instructionsTitle.w / 2;
	instructionsTitle.y = 80;
	instructionsTitle.Update();
	std::vector<Text*> userScores;

	int limit = users.size();
	std::cout << users.size() << std::endl;

	createRegister->label->setString("  Play");
	int y = 180;

	clouds.render.setColor(sf::Color(255, 255, 255, 200));


	Text h1("Welcome to Typing Game!", 20, WIDTH / 2, 180, sf::Color(60, 60, 60), true, &font);
	Text h2("This Game contains an Interactive UI to improve typing speed", 20, WIDTH / 2, 230, sf::Color(60, 60, 60), true, &font);
	Text h3("Avoid Bombs and Protect the planes to proceed", 20, WIDTH / 2, 280, sf::Color(60, 60, 60), true, &font);
	Text h4("Type words to destroy the Bombs", 20, WIDTH / 2, 330, sf::Color(60, 60, 60), true, &font);
	Text h5("Type as many words as possible! Made By Talal!", 20, WIDTH / 2, 380, sf::Color(60, 60, 60), true, &font);

	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (backRegister->Event(event)) {
				next = titleScreen;
				f->display = 1;
				end = 1;
			};
			if (createRegister->Event(event)) {
				if (users.size() > 0) {
					next = SelectionScreen;
				}
				else {
					next = CreateScreen;
				}

				f->display = 1;
				end = 1;
			};
		}


		mouse = sf::Mouse::getPosition(*window);
		clouds.Update();

		if (createRegister->hovered || backRegister->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);


		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		if (createRegister->hovered || backRegister->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);

		clouds.Update();




		window->clear(sf::Color(120, 182, 230));
		window->draw(clouds.render);
		window->draw(instructionsTitle.render);
		window->draw(h1.render);
		window->draw(h2.render);
		window->draw(h3.render);
		window->draw(h4.render);
		window->draw(h5.render);
		createRegister->Draw(window);
		backRegister->Draw(window);
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}
		window->display();

	}
	CloseGame();
}


void Game() {
	int end = 0;
	void (*next)() = GameOver;
	std::vector <int> Columns = {300,300,300,300,300};

	int score_c = 0;
	int level_c = 1;
	int mistakes_c = 0;
	int words = 0;
	int letters = 0;
	int lives_c = 3;
	float progress_c = 0;
	int active = -1;

	window->setMouseCursor(arrow);

	sf::RectangleShape bar(sf::Vector2f(370,15));
	bar.setFillColor(sf::Color::Transparent);
	bar.setOutlineColor(sf::Color(60, 60, 60));
	bar.setOutlineThickness(2);
	bar.setPosition(260, 26);

	sf::RectangleShape fill(sf::Vector2f(0, 15));
	fill.setFillColor(sf::Color(99, 158, 230));
	fill.setPosition(260, 26);

	std::vector<std::string> *wordData;
	if (difficulty == 1) {
		wordData = &words3;
	}
	else if (difficulty == 2) {
		wordData = &words4;
	}
	else if (difficulty == 3) {
		wordData = &words5;
	}
	else {
		wordData = &words6;
	}

	std::string word;
	std::vector<char> initials;



	pointer.y = bar.getPosition().y - 10;
	pointer.x = bar.getPosition().x - 15;

	sf::Clock clock;
	sf::Time time;
	clock.restart();

	int levelTimer = 0;
	int levelTimer2 = 0;
	int levelStart = 0;

	for (int i = 0; i < Columns.size(); i++) {
		planes[i]->Reset();
		bombs[i]->Reset("");
		planes[i]->active = 0;
		bombs[i]->active = 0;
		level_title->Update("Level " + std::to_string(level_c));
		level_title->display = true;
	}



	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (event.type == sf::Event::TextEntered) {
				if (pointer.x < 610 && levelStart != 0) {
					letters++;
				}

				if (active == -1) {
					for (int i = 0; i < bombs.size(); i++) {
						if (event.text.unicode == bombs[i]->text[0] && bombs[i]->active) {
							active = i;
							score_c++;
							break;
						}
					}
					if (score_c > 0) {
						score_c--;
					}

				}
				if (active != -1) {
					bombs[active]->Event(event, &score_c, &mistakes_c);
				}
				if (active != -1) {
					if (bombs[active]->complete) {
						active = -1;
					}
				}
			}
		}

		if (pointer.x < 610 && levelStart != 0) {
			time += clock.getElapsedTime();
			clock.restart();
		}
		else {
			clock.restart();
		}


		if (levelStart == 0) {
			levelTimer++;
			levelTimer2++;
			if (levelTimer > 80) {
				if (level_title->display) {
					level_title->display = false;
				}
				else {
					level_title->display = true;

				}
				levelTimer = 0;
			}
			if (levelTimer2 > 640) {
				levelStart = 1;
				for (int i = 0; i < Columns.size(); i++) {
					planes[i]->active = 1;
					bombs[i]->active = 1;
					bombs[i]->finish = false;
					word = (*wordData)[rand() % (*wordData).size()];
					while (std::find(initials.begin(), initials.end(), word[0]) != initials.end()) {
						word = (*wordData)[rand() % (*wordData).size()];
					}
					bombs[i]->Reset(word);
					initials.push_back(bombs[i]->text[0]);
				}
			}
		}


		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		if (pointer.x < 610 && levelStart) {
			pointer.x += 0.1;
			fill.setSize(sf::Vector2f(fill.getSize().x + 0.1, 15));
		}
		else {
			for (int i = 0; i < bombs.size(); i++) {
				bombs[i]->finish = true;
			}
		}

		wpm->Update("WPM: " + std::to_string((int)((letters - mistakes_c) / (time.asSeconds() == 0? 1: time.asSeconds()) * 60 / 5)));
		level->Update("Level " + std::to_string(level_c));
		score->Update("Score: " + std::to_string(score_c));
		lives->Update("Lives: " + std::to_string(lives_c > 0 ? lives_c : 0));
		accuracy->Update("Accuracy: " + std::to_string((int)((float)(letters - mistakes_c) / (float) (letters==0?1:letters) * 100)) + "%");
		pointer.Update();

		for (int i = 0; i < Columns.size(); i++) {
			if (bombs[i]->finish && bombs[i]->hspeed == 0 && levelStart && planes[i]->start) {
				planes[i]->start = false;
				planes[i]->limit = 1000;
			}
			if (bombs[i]->x < -bombs[i]->w || bombs[i]->y > HEIGHT + 200 || bombs[i]->render.getColor().a <= 0) {
				for (int j = 0; j < initials.size(); j++) {
					if (initials[j] == bombs[i]->initial[0]) {
						initials.erase(initials.begin() + j);
						break;
					}
				}
				word = (*wordData)[rand() % (*wordData).size()];
				while (std::find(initials.begin(), initials.end(), word[0]) != initials.end()) {
					word = (*wordData)[rand() % (*wordData).size()];
				}
				bombs[i]->Reset(word);
				initials.push_back(bombs[i]->text[0]);
			}
			if (bombs[i]->x < planes[i]->x + planes[i]->w &&
				bombs[i]->x + bombs[i]->w > planes[i]->x &&
				bombs[i]->y < planes[i]->y + planes[i]->h &&
				bombs[i]->y + bombs[i]->h > planes[i]->y && !bombs[i]->complete && bombs[i]->active && planes[i]->active) {
				if (planes[i]->collision != true) {
					planes[i]->collision = true;
					lives_c--;
					bombs[i]->collision = true;
					bombs[i]->finish = true;

					if (active == i) {
						active = -1;
					}
				}

			}
			planes[i]->Update();
			bombs[i]->Update();
		}

		if ((planes[0]->x > WIDTH || !planes[0]->active && planes[0]->collision) &&
			(planes[1]->x > WIDTH || !planes[1]->active && planes[1]->collision) &&
			(planes[2]->x > WIDTH || !planes[2]->active && planes[2]->collision) &&
			(planes[3]->x > WIDTH || !planes[3]->active && planes[3]->collision) &&
			(planes[4]->x > WIDTH || !planes[4]->active && planes[4]->collision)) {
			levelStart = 0;
			level_c++;
			level_title->Update("Level " + std::to_string(level_c));
			level_title->display = true;
			levelTimer = 0;
			levelTimer2 = 0;
			pointer.x = bar.getPosition().x - 15;
			fill.setSize(sf::Vector2f(0, 15));
			active = -1;
			for (int i = 0; i < planes.size(); i++) {
				planes[i]->Reset();
			}
		}

		if (lives_c <= 0) {
			currentAccuracy = (int)((float)(letters - mistakes_c) / (float)(letters == 0 ? 1 : letters) * 100);
			currentScore = score_c;
			currentWPM = (int)(letters / (time.asSeconds() == 0 ? 1 : time.asSeconds()) * 60 / 5);
			wpms[activeUser] = currentWPM;
			if (currentScore > highScores[activeUser]) {
				highScores[activeUser] = currentScore;
			}
			next = GameOver;
			f->display = 1;
			end = 1;
		}

		clouds.Update();
		window->clear(sf::Color(120, 182, 230));
		window->draw(sun.render);
		window->draw(clouds.render);
		window->draw(score->render);
		window->draw(wpm->render);
		window->draw(accuracy->render);
		window->draw(progress->render);
		window->draw(level->render);
		window->draw(lives->render);
		window->draw(bar);
		window->draw(fill);
		window->draw(pointer.render);
		if (level_title->display == 1) {
			window->draw(level_title->render);
		}
		for (int i = 0; i < Columns.size(); i++) {
			planes[i]->Draw(window);
			bombs[i]->Draw(window);
		}
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}

		window->display();

	}
}

void CloseGame() {
	std::ofstream outputFile("Assets\\users.txt");
	for (int i = 0; i < users.size(); i++) {
		if (i == activeUser) {
			outputFile << users[i] << "," << passwords[i] << "," << wpms[i] << "," << highScores[i] << ",1" << "\n";
		}
		else {
			outputFile << users[i] << "," << passwords[i] << "," << wpms[i] << "," << highScores[i] << ",0" << "\n";
		}

	}
	window->close();
	exit(0);
}

void CreateScreen() {
	int end = 0;
	sf::Vector2i mouse;
	void (*next)() = NULL;

	createTitle.x = WIDTH / 2 - profileTitle.w / 2;
	createTitle.y = 80;
	createTitle.Update();

	createRegister->label->setString("Create");

	clouds.render.setColor(sf::Color(255, 255, 255, 200));

	UsernameInput->Reset();
	PasswordInput->Reset();

	registerWarning->Update("");

	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (backRegister->Event(event)) {
				if (users.size() > 0) {
					next = SelectionScreen;
				}
				else {
					next = titleScreen;
				}

				f->display = 1;
				end = 1;
			};
			if (createRegister->Event(event)) {
				if (UsernameInput->text != "" && PasswordInput->text != "") {
					bool found = false;
					for (int i = 0; i < users.size(); i++) {
						if (UsernameInput->text == users[i]) {
							found = true;
							break;
						}
					}
					if (!found) {
						users.push_back(UsernameInput->text);
						passwords.push_back(PasswordInput->text);
						wpms.push_back(0);
						highScores.push_back(0);

						activeUser = users.size() - 1;

						next = SelectionScreen;
						f->display = 1;
						end = 1;
					}
					else {
						registerWarning->Update("Username already exists!");
					}
				}
				else {
					registerWarning->Update("Please fill in all fields!");
				}
			}
			UsernameInput->Event(event);
			PasswordInput->Event(event);
		}


		mouse = sf::Mouse::getPosition(*window);
		clouds.Update();


		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		if (createRegister->hovered || backRegister->hovered || UsernameInput->hovered || PasswordInput->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);
		UsernameInput->Update(mouse.x, mouse.y, window);
		PasswordInput->Update(mouse.x, mouse.y, window);

		clouds.Update();




		window->clear(sf::Color(120, 182, 230));
		window->draw(clouds.render);
		window->draw(createTitle.render);
		createRegister->Draw(window);
		backRegister->Draw(window);
		UsernameInput->Draw(window);
		PasswordInput->Draw(window);
		window->draw(registerWarning->render);
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}

		window->display();

	}
}

void ChangeScreen() {
	int end = 0;
	sf::Vector2i mouse;
	void (*next)() = NULL;

	profileTitle.x = WIDTH / 2 - profileTitle.w / 2;
	profileTitle.y = 80;
	profileTitle.Update();

	createRegister->label->setString("Change");

	clouds.render.setColor(sf::Color(255, 255, 255, 200));

	UsernameInput->Reset();
	PasswordInput->Reset();

	registerWarning->Update("");

	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (backRegister->Event(event)) {
				next = SelectionScreen;
				f->display = 1;
				end = 1;
			};
			if (createRegister->Event(event)) {
				if (UsernameInput->text != "" && PasswordInput->text != "") {
					bool found = false;
					int i;
					for (i = 0; i < users.size(); i++) {
						if (UsernameInput->text == users[i] && PasswordInput->text == passwords[i]) {
							found = true;
							break;
						}
					}
					if (found) {
						activeUser = i;
						next = SelectionScreen;
						f->display = 1;
						end = 1;
					}
					else {
						registerWarning->Update("Username or password is incorrect!");
					}
				}
				else {
					registerWarning->Update("Please fill in all fields!");
				}
			}
			UsernameInput->Event(event);
			PasswordInput->Event(event);
		}


		mouse = sf::Mouse::getPosition(*window);
		clouds.Update();


		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		if (createRegister->hovered || backRegister->hovered || UsernameInput->hovered || PasswordInput->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		createRegister->Update(mouse.x, mouse.y, window);
		backRegister->Update(mouse.x, mouse.y, window);
		UsernameInput->Update(mouse.x, mouse.y, window);
		PasswordInput->Update(mouse.x, mouse.y, window);

		clouds.Update();




		window->clear(sf::Color(120, 182, 230));
		window->draw(clouds.render);
		window->draw(profileTitle.render);
		createRegister->Draw(window);
		backRegister->Draw(window);
		UsernameInput->Draw(window);
		PasswordInput->Draw(window);
		window->draw(registerWarning->render);
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}

		window->display();

	}
}

void SelectionScreen() {
	int end = 0;
	sf::Vector2i mouse;
	void (*next)() = NULL;

	sf::RectangleShape cover(sf::Vector2f(269, 45));
	cover.setFillColor(sf::Color::Transparent);
	cover.setOutlineThickness(2);
	cover.setOutlineColor(sf::Color(40, 59, 144));
	cover.setPosition(195, 215);

	propertiesTitle.x = WIDTH / 2 - propertiesTitle.w / 2;
	propertiesTitle.y = 80;
	propertiesTitle.Update();

	selectionName->x = 40 + selectionName->w / 2;
	selectionName->Modify();

	selectionDifficulty->x = 40 + selectionDifficulty->w / 2;
	selectionDifficulty->Modify();

	if (users.size() > 0) {
		selectionData->Update(users[activeUser]);
	}

	selectionData->x = 220 + selectionData->w / 2;
	selectionData->Modify();


	clouds.render.setColor(sf::Color(255, 255, 255, 200));

	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (playSelected->Event(event)) {
				next = Game;
				f->display = 1;
				end = 1;
			}
			if (backSelected->Event(event)) {
				next = titleScreen;
				f->display = 1;
				end = 1;
			};
			if (scoreButton->Event(event)) {
				next = Scoreboard;
				f->display = 1;
				end = 1;
			}
			if (changeButton->Event(event)) {
				next = ChangeScreen;
				f->display = 1;
				end = 1;
			};
			if (createButton->Event(event)) {
				next = CreateScreen;
				f->display = 1;
				end = 1;
			};
			if (difficulty1->Event(event)) {
				difficulty1->Selection = 1;
				difficulty2->Selection = 0;
				difficulty3->Selection = 0;
				difficulty4->Selection = 0;
				difficulty = 1;
			}
			if (difficulty2->Event(event)) {
				difficulty1->Selection = 0;
				difficulty2->Selection = 1;
				difficulty3->Selection = 0;
				difficulty4->Selection = 0;
				difficulty = 2;
			}
			if (difficulty3->Event(event)) {
				difficulty1->Selection = 0;
				difficulty2->Selection = 0;
				difficulty3->Selection = 1;
				difficulty4->Selection = 0;
				difficulty = 3;
			}
			if (difficulty4->Event(event)) {
				difficulty1->Selection = 0;
				difficulty2->Selection = 0;
				difficulty3->Selection = 0;
				difficulty4->Selection = 1;
				difficulty = 4;
			}
		}


		mouse = sf::Mouse::getPosition(*window);
		clouds.Update();


		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		if (difficulty1->hovered || difficulty2->hovered || difficulty3->hovered || difficulty4->hovered || playSelected->hovered || backSelected->hovered || scoreButton->hovered || createButton->hovered || changeButton->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		difficulty1->Update(mouse.x, mouse.y, window);
		difficulty2->Update(mouse.x, mouse.y, window);
		difficulty3->Update(mouse.x, mouse.y, window);
		difficulty4->Update(mouse.x, mouse.y, window);
		playSelected->Update(mouse.x, mouse.y, window);
		backSelected->Update(mouse.x, mouse.y, window);
		scoreButton->Update(mouse.x, mouse.y, window);
		createButton->Update(mouse.x, mouse.y, window);
		changeButton->Update(mouse.x, mouse.y, window);

		clouds.Update();




		window->clear(sf::Color(120, 182, 230));
		window->draw(clouds.render);
		window->draw(propertiesTitle.render);
		window->draw(selectionName->render);
		window->draw(selectionData->render);
		window->draw(selectionDifficulty->render);
		difficulty1->Draw(window);
		difficulty2->Draw(window);
		difficulty3->Draw(window);
		difficulty4->Draw(window);
		playSelected->Draw(window);
		scoreButton->Draw(window);
		backSelected->Draw(window);
		createButton->Draw(window);
		changeButton->Draw(window);
		window->draw(cover);
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}

		window->display();

	}
}

void LoadingScreen() {
	int end = 0;
	sf::RectangleShape bar(sf::Vector2f(WIDTH - 500, 15));
	sf::RectangleShape loading(sf::Vector2f(10, 15));
	bar.setPosition(250, HEIGHT / 2 + 16 / 2 + 50);
	bar.setFillColor(sf::Color::Transparent);
	bar.setOutlineColor(sf::Color(40, 59, 144));
	bar.setOutlineThickness(2);
	loading.setPosition(250, bar.getPosition().y);
	loading.setFillColor(sf::Color(99, 158, 230));
	pointer.y = bar.getPosition().y - 10;
	pointer.x = 235;
	title.x = WIDTH / 2 - title.w / 2;
	title.y = HEIGHT / 2 - title.h / 2 - 50;
	title.Update();
	while (1) {
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
		}

		if (f->shape->getFillColor().a < 200) {
			if (pointer.x < WIDTH - 270) {
				pointer.x += 0.75;
				loading.setSize(sf::Vector2f(loading.getSize().x + 0.75, 15));
			}
		}


		pointer.Update();

		window->clear(sf::Color(120, 182, 230));
		window->draw(bar);
		window->draw(loading);
		window->draw(pointer.render);
		window->draw(title.render);

		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}

		if (end && pointer.x >= WIDTH - 270)
			f->FadeIn(window, titleScreen);

		window->display();

	}
}

void titleScreen() {
	int end = 0;
	sf::Vector2i mouse;

	title.x = WIDTH / 2 - title.w / 2;
	title.y = 120;
	title.Update();

	void (*next)() = NULL;

	clouds.render.setColor(sf::Color(255, 255, 255, 200));

	while (1) {
		clouds.x -= 0.5;
		sf::Event event;
		while (window->pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				CloseGame();
			}
			if (playButton->Event(event)) {
				if (users.size() > 0) {
					next = SelectionScreen;
				}
				else {
					next = CreateScreen;
				}

				f->display = 1;
				end = 1;
			};
			if (quitButton->Event(event)) {
				window->close();
				CloseGame();
			};
			if (helpButton->Event(event)) {
				next = HelpScreen;
				f->display = 1;
				end = 1;
			};

		}

		if (clouds.x < -WIDTH * 2)
			clouds.x = 0;

		mouse = sf::Mouse::getPosition(*window);
		clouds.Update();

		if (playButton->hovered || quitButton->hovered || helpButton->hovered)
			window->setMouseCursor(hand);
		else
			window->setMouseCursor(arrow);

		playButton->Update(mouse.x, mouse.y, window);
		quitButton->Update(mouse.x, mouse.y, window);
		helpButton->Update(mouse.x, mouse.y, window);

		window->clear(sf::Color(120,182,230));
		window->draw(clouds.render);
		window->draw(title.render);
		window->draw(version->render);
		playButton->Draw(window);
		quitButton->Draw(window);
		helpButton->Draw(window);
		window->draw(logo1.render);
		window->draw(logo2.render);
		window->draw(logo3.render);
		window->draw(logo4.render);
		if (!end) {
			f->display = 0;
			f->FadeOut(window, &end);
		}
		else if (f->display) {
			f->FadeIn(window, next);
		}
		window->draw(author.render);

		window->display();

	}
}


