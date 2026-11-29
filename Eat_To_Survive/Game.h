#pragma once

#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

#include <ctime>

class Game
{
private:
	sf::VideoMode videoMode;
	sf::RenderWindow* window;
	bool endGame;

	void initVars();
	void initWindow();
public:
	Game();
	~Game();

	const bool running() const;

	void pollEvents();

	void update();
	void render();
};

