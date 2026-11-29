#include "Game.h"

int main() 
{
	srand(time(0));

	// Game object

	Game game;

	// Game loop

	while (game.running())
	{
		game.update();
		game.render();
	}

	return 0;
}