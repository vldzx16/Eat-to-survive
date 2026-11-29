#include "Player.h"

void Player::initVars()
{
	this->movementSpeed = 5.f;
}

void Player::initSprite()
{
	this->sprite.setFillColor(sf::Color::Blue);
	this->sprite.setSize(sf::Vector2f(60.f, 60.f));
}

Player::Player(float x, float y)
{
	this->sprite.setPosition(sf::Vector2f(x, y));

	this->initVars();
	this->initSprite();
}

Player::~Player()
{

}

void Player::updateInput()
{
	// KB input
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
	{
		this->sprite.move(-sf::Vector2f(this->movementSpeed, 0.f));
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
	{
		this->sprite.move(sf::Vector2f(this->movementSpeed, 0.f));
	}


	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
	{
		this->sprite.move(-sf::Vector2f(0.f, this->movementSpeed));
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
	{
		this->sprite.move(-sf::Vector2f(0.f, -this->movementSpeed));
	}
}

void Player::update()
{
	// Window margin collision

	
	// Input
	this->updateInput();
}

void Player::render(sf::RenderTarget* target)
{
	target->draw(this->sprite);
}