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
	int hp;
	int MAX_HP;

	void initVars();
	void initSprite();
public:
	Player(float x = 0.f, float y = 0.f);
	~Player();
	
	const sf::RectangleShape getShape() const;

	void updateInput();
	void handleWindowBounds(const sf::RenderTarget* target);
	void update(const sf::RenderTarget* target);
	void render(sf::RenderTarget* target);
};

