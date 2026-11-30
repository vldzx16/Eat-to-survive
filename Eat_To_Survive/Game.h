#pragma once

#include <ctime>
#include <vector>
#include <iostream>
#include <sstream>

#include "Player.h"
#include "Ball.h"
#include "BombBall.h"

class Game
{
private:
	// Initializes window and other vars
	sf::VideoMode videoMode;
	sf::RenderWindow* window;
	bool endGame;

	// Initializes the player object
	Player player;

	std::vector<Ball> Balls;
	std::vector<BombBall> BombBalls;

	float spawnTimerMax;
	float spawnTimer;
	int maxBalls;
	int maxBombBalls;
	int maxTotalBalls;
	int points;
	int damage;

	sf::Font font;
	sf::Text uiText;

	sf::Text endGameText;

	// Initializing functions
	void initVars();
	void initWindow();
	void initFont();
	void initText();
public:
	// Constructor / Destructor
	Game();
	~Game();

	//

	const bool& getEndGame() const;

	// Game loop utils
	const bool running() const;

	void pollEvents();

	// Main logic functions
	void spawnBalls();
	void renderBalls();
	void checkCollisions();
	void updateCollision();
	void updateText();
	void renderUi(sf::RenderTarget* target);
	void update();
	void render();
};

