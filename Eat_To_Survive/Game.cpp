#include "Game.h"

void Game::initVars()
{
	this->window = nullptr;
	this->endGame = false;
}

void Game::initWindow()
{
	this->videoMode = sf::VideoMode({ 800, 600 });
	this->window = new sf::RenderWindow(videoMode, "Eat to survive", sf::Style::Close | sf::Style::Titlebar);
	this->window->setFramerateLimit(60);
}

Game::Game()
{
	this->initVars();
	this->initWindow();
}

Game::~Game()
{
	delete this->window;
}

const bool Game::running() const
{
	return this->window->isOpen();
}

void Game::pollEvents()
{
	while (const std::optional event = window->pollEvent())
	{
		if (event->is<sf::Event::Closed>() || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
			this->window->close();
	}
}

void Game::update()
{
	this->pollEvents();
	this->player.update();
}

void Game::render()
{
	this->window->clear();

	this->player.render(this->window);

	this->window->display();
}
