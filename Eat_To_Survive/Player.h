#pragma once

#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class Player
{
private:
	sf::RectangleShape sprite;
	float movementSpeed;

	void initVars();
	void initSprite();
public:
	Player(float x = 0.f, float y = 0.f);
	~Player();

	void updateInput();
	void update();
	void render(sf::RenderTarget* target);
};

