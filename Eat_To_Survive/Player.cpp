#include "Player.h"

void Player::initTextures()
{
	this->sprite_lw.loadFromFile("Textures/Player/sprite_lw.png");
	this->sprite_rw.loadFromFile("Textures/Player/sprite_rw.png");
}

void Player::initVars()
{
	this->movementSpeed = 5.f;
	this->MAX_HP = 5;
	this->hp = MAX_HP;
}

void Player::initSprite()
{
	this->sprite.setSize(sf::Vector2f(50.f, 50.f));
	this->sprite.setOutlineColor(sf::Color(20, 37, 61));
	this->sprite.setOutlineThickness(3.0f);
	this->sprite.setTexture(&sprite_lw);
}

Player::Player(float x, float y)
{
	this->sprite.setPosition(sf::Vector2f(x, y));

	this->initTextures();
	this->initVars();
	this->initSprite();
}

Player::~Player()
{

}

sf::RectangleShape& Player::getShape()
{
	return this->sprite;
}

void Player::takeDamage(const int amount)
{
	if (this->hp >= 1)
		this->hp -= amount;
	else
		return;
}

const int Player::getHp()
{
	return this->hp;
}

const int Player::getMaxHp()
{
	return this->MAX_HP;
}

void Player::updateInput()
{
	// KB input
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
	{
		this->sprite.move(-sf::Vector2f(this->movementSpeed, 0.f));
		this->sprite.setTexture(&sprite_lw);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
	{
		this->sprite.move(sf::Vector2f(this->movementSpeed, 0.f));
		this->sprite.setTexture(&sprite_rw);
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

void Player::handleWindowBounds(const sf::RenderTarget* target)
{
	sf::FloatRect playerBounds = this->sprite.getGlobalBounds();
	sf::Vector2f position = this->sprite.getPosition();

	// Left-Right
	if (playerBounds.position.x <= 0.f)
		position.x -= playerBounds.position.x;
	if (playerBounds.position.x + playerBounds.size.x >= target->getSize().x)
		position.x -= (playerBounds.position.x + playerBounds.size.x - target->getSize().x);

	//Top-Bottom
	if (playerBounds.position.y <= 0.f)
		position.y -= playerBounds.position.y;
	if (playerBounds.position.y + playerBounds.size.y >= target->getSize().y)
		position.y -= (playerBounds.position.y + playerBounds.size.y - target->getSize().y);

	this->sprite.setPosition(position);
}

void Player::update(const sf::RenderTarget* Window)
{
	// Input
	this->updateInput();

	// Window margin collision
	this->handleWindowBounds(Window);
}

void Player::render(sf::RenderTarget* target)
{
	target->draw(this->sprite);
}