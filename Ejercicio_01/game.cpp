#include "game.h"
#include <cstdlib>
#include <time.h>
#include "main_menu.h"
#include "minigame_sums.h"
#include "minigame_trivia.h"
#include "minigame_definitions.h"

Game::Game()
{
	srand(static_cast<unsigned int>(time(0)));
	isRunning = true;
	currentScene = new MainMenu();
}

Game::~Game()
{
	if (currentScene != nullptr)
	{
		delete currentScene;
	}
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
	delete currentScene;
	currentScene = nullptr;

	switch (scene)
	{
	case SceneType::MainMenu:
		currentScene = new MainMenu();
		break;
	case SceneType::MinigameSums:
		currentScene = new MinigameSums();
		break;
	case SceneType::MinigameTrivia:
		currentScene = new MinigameTrivia();
		break;
	case SceneType::MinigameDefinitions:
		currentScene = new MinigameDefinitions();
		break;
	case SceneType::Exit:
		isRunning = false;
		break;
	default:
		break;
	}
}
