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
	this->points = 0;
	this->damage = 1;
}

void Game::initWindow()
{
	this->videoMode = sf::VideoMode({ 800, 600 });
	this->window = new sf::RenderWindow(videoMode, "Eat to survive", sf::Style::Close | sf::Style::Titlebar);
	this->window->setFramerateLimit(60);
}

void Game::initFont()
{
	if (!this->font.openFromFile("Fonts/Tiny5.ttf"))
	{
		std::cout << ":: ERROR >> FONT NOT INITIALIZED >> Fonts/Tiny5.ttf >> Game::initFont() ::" << std::endl;
	}
}

void Game::initText()
{
	this->uiText.setFillColor(sf::Color::White);
	this->uiText.setCharacterSize(32);

	this->endGameText.setFillColor(sf::Color::Red);
	this->endGameText.setCharacterSize(42);
	this->endGameText.setPosition(sf::Vector2f(20.f, this->window->getSize().y / 2));
	this->endGameText.setString("GAME OVER! PRESS ESCAPE TO EXIT.");
}

Game::Game() : uiText(this->font), endGameText(this->font)
{
	this->initVars();
	this->initWindow(); 
	this->initFont();
	this->initText();
}

Game::~Game()
{
	delete this->window;
}

const bool& Game::getEndGame() const
{
	return this->endGame;
}

const bool Game::running() const
{
	return (this->window->isOpen());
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
			this->points++;

			this->player.getShape().setSize(sf::Vector2f(this->player.getShape().getSize().x + 1.f, this->player.getShape().getSize().y + 1.f));
		}
	}
	for (int i = 0; i < this->BombBalls.size(); i++)
	{
		if (this->player.getShape().getGlobalBounds().findIntersection(this->BombBalls[i].getShape().getGlobalBounds()))
		{
			this->BombBalls.erase(this->BombBalls.begin() + i);
			this->player.takeDamage(this->damage);

			if (this->player.getHp() == 0)
				this->endGame = true;

			std::cout << this->player.getHp() << std::endl;
		}
	}
}

void Game::updateCollision()
{
	//Check for collisions
	
	this->checkCollisions();
}

void Game::updateText()
{
	std::stringstream ss;
	ss << " Points: " << this->points << "\n"
		<< " Health: " << this->player.getHp() << " / " << this->player.getMaxHp();

	this->uiText.setString(ss.str());
}

void Game::renderUi(sf::RenderTarget* target)
{
	target->draw(this->uiText);
}

void Game::update()
{
	this->pollEvents();

	if (this->endGame == false)
	{
		this->spawnBalls();
		this->player.update(this->window);
		this->updateCollision();
		this->updateText();
	}
}

void Game::render()
{
	this->window->clear();

	this->player.render(this->window);

	this->renderBalls();
	//Render ui

	this->renderUi(this->window);

	if (this->endGame == true)
	{
		this->window->draw(this->endGameText);
	}

	this->window->display();
}
