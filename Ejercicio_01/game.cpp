#include "game.h"


Game::Game()
{
}

void Game::run()
{
	currentScene->Update();
	currentScene->Draw();
	
	SceneType next = currentScene->ShouldTransition();
	if (next != currentScene->type)
		changeScene(next);
}

void Game::changeScene(SceneType scene)
{
}
