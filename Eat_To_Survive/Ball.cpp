#include "Ball.h"

const sf::Color Ball::chooseBallColor(bool isEnemy)
{
	int r, g, b;
	int RGBColor[3] = {};

	if (isEnemy)
	{
		ball.setOutlineThickness(5.0f);
		ball.setOutlineColor(sf::Color(38, 11, 6));

		return sf::Color(255, 0, 0);
	}
	else
	{
		for (int i = 0; i < 3; i++)
		{
			int randX = rand() % 3;
			int randY = rand() % 3;

			if (i == 0 && RGBCodes[randX][randY] == 255)
			{
				do {
					randX = rand() % 3;
					randY = rand() % 3;
				} while (RGBCodes[randX][randY] == 255);
			}

			RGBColor[i] = RGBCodes[randX][randY];
		}
	}

	r = RGBColor[0];
	g = RGBColor[1];
	b = RGBColor[2];

	return sf::Color(r, g, b);
}

sf::Vector2f Ball::randomPositionGenerator(const sf::RenderWindow* window)
{	
	const float MARGIN = 5.0f;

	const int MAX_X = window->getSize().x - (this->ball.getGlobalBounds().size.x + MARGIN);
	const int MAX_Y = window->getSize().y - (this->ball.getGlobalBounds().size.y + MARGIN);

	return sf::Vector2f(
		static_cast<float>(rand() % MAX_X),
		static_cast<float>(rand() % MAX_Y)
	);
}

void Ball::initShape(const sf::RenderWindow* window)
{
	this->ball.setRadius(static_cast<float>(rand() % 10 + 5));
	this->ball.setPosition(randomPositionGenerator(window));
}

Ball::Ball(const sf::RenderWindow* window)
{
	this->ball.setFillColor(chooseBallColor(false));
	this->initShape(window);
}

Ball::~Ball()
{

}

const sf::CircleShape Ball::getShape() const
{
	return this->ball;
}

void Ball::update()
{

}

void Ball::render(sf::RenderTarget* target)
{
	target->draw(this->ball);
}