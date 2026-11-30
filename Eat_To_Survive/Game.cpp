#include "Game.h"

void Game::initVars()
{
	this->window = nullptr;
	this->endGame = false;
	this->spawnTimerMax = 10.f;
	this->spawnTimer = this->spawnTimerMax;
	this->maxBalls = 8;
	this->maxBombBalls = 4;
	this->maxTotalBalls = 12;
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

void Game::spawnBalls()
{
	bool isBombBall = false;
	//Timer
	if (this->spawnTimer < this->spawnTimerMax)
		this->spawnTimer += 1.f;
	else
	{	
		rand() % 3 + 1 == 1 ? isBombBall = true : isBombBall = false;

		if ((this->Balls.size() + this->BombBalls.size()) < this->maxTotalBalls)
		{
			if (!isBombBall)
			{
				if (this->Balls.size() < this->maxBalls)
				{
					this->Balls.push_back(Ball(this->window));

					this->spawnTimer = 0.f;
					std::cout << "Normal" << std::endl;
				}
			}
			else
			{
				if (this->BombBalls.size() < this->maxBombBalls)
				{
					this->BombBalls.push_back(BombBall(this->window));

					this->spawnTimer = 0.f;
					std::cout << "Bomb" << std::endl;
				}
			}
		}
	}
}

void Game::renderBalls()
{
	for (auto& i : this->Balls)
	{
		i.render(this->window);
	}

	for (auto& i : this->BombBalls)
	{
		i.render(this->window);
	}
}

void Game::checkCollisions()
{
	for (int i = 0; i < this->Balls.size(); i++)
	{
		if (this->player.getShape().getGlobalBounds().findIntersection(this->Balls[i].getShape().getGlobalBounds()))
		{
			this->Balls.erase(this->Balls.begin() + i);
		}
	}
	for (int i = 0; i < this->BombBalls.size(); i++)
	{
		if (this->player.getShape().getGlobalBounds().findIntersection(this->BombBalls[i].getShape().getGlobalBounds()))
		{
			this->BombBalls.erase(this->BombBalls.begin() + i);
		}
	}
}

void Game::updateCollision()
{
	//Check for collisions
	
	this->checkCollisions();
}

void Game::update()
{
	this->pollEvents();

	this->spawnBalls();
	this->player.update(this->window);
	this->updateCollision();
}

void Game::render()
{
	this->window->clear();

	this->player.render(this->window);

	this->renderBalls();

	this->window->display();
}
