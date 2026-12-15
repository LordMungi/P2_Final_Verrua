#include "game.h"
#include "main_menu.h"

Game::Game()
{
	isRunning = true;
	currentScene = new MainMenu();
}

Game::~Game()
{
	delete currentScene;
}

void Game::run()
{
	while (isRunning)
	{
		currentScene->Update();
		currentScene->Draw();
		
		SceneType next = currentScene->ShouldTransition();
		if (next != currentScene->type)
			changeScene(next);
	}
}

void Game::changeScene(SceneType scene)
{
	switch (scene)
	{
	case SceneType::MainMenu:
		break;
	case SceneType::MinigameSums:
		break;
	case SceneType::MinigameTrivia:
		break;
	case SceneType::MinigameDefinitions:
		break;
	case SceneType::Exit:
		isRunning = false;
		break;
	default:
		break;
	}
}
