#pragma once

#include <ctime>
#include "Player.h"

class Game
{
private:
	// Initializes window and other vars
	sf::VideoMode videoMode;
	sf::RenderWindow* window;
	bool endGame;

	// Initializes the player object
	Player player;

	// Initializing functions
	void initVars();
	void initWindow();
public:
	// Constructor / Destructor
	Game();
	~Game();

	// Game loop utils
	const bool running() const;

	void pollEvents();

	// Main logic functions
	void update();
	void render();
};

