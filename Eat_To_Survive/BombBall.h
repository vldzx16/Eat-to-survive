#pragma once
#include "Ball.h"

class BombBall : public Ball
{
private:
	bool isEnemy;

	void initVars();
public:
	BombBall(const sf::RenderWindow* window);
	~BombBall();
};

