#include "BombBall.h"

void BombBall::initVars()
{
	this->isEnemy = true;
}

BombBall::BombBall(const sf::RenderWindow* window) : Ball(window)
{	
	this->initVars();

	this->ball.setFillColor(chooseBallColor(isEnemy));
	this->initShape(window);
}

BombBall::~BombBall()
{

}