#pragma once

#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <vector>

class Ball
{
private:
	int RGBCodes[3][3] = {
		{255, 125, 113},
		{162, 87, 30},
		{209, 114, 0}
	};

	sf::Vector2f randomPositionGenerator(const sf::RenderWindow* window);
protected:
	sf::CircleShape ball;

	void initShape(const sf::RenderWindow* window);
public:
	Ball(const sf::RenderWindow* window);
	~Ball();

	const sf::CircleShape getShape() const;

	const sf::Color chooseBallColor(bool isEnemy);

	void update();
	void render(sf::RenderTarget* target);
};

