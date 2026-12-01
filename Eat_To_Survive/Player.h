#pragma once

#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class Player
{
private:
	sf::RectangleShape sprite;

	sf::Texture sprite_rw;
	sf::Texture sprite_lw;

	float movementSpeed;
	int hp;
	int MAX_HP;

	void initTextures();
	void initVars();
	void initSprite();
public:
	Player(float x = 0.f, float y = 0.f);
	~Player();
	
	sf::RectangleShape& getShape();

	void takeDamage(const int amount);
	const int getHp();
	const int getMaxHp();
	void updateInput();
	void handleWindowBounds(const sf::RenderTarget* target);
	void update(const sf::RenderTarget* target);
	void render(sf::RenderTarget* target);
};

