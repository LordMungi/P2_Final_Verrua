#include "minigame_trivia.h"
#include <conio.h>
#include <iostream>
#include "AwesomeLibrary.h"

using namespace std;

MinigameTrivia::MinigameTrivia()
{
	system("cls");
	type = SceneType::MinigameTrivia;
	nextScene = SceneType::MinigameTrivia;
	hideCursor();

	isCheatMode = false;
	currentState = TriviaGameState::Starting;
}

void MinigameTrivia::LoadQuestions(TriviaCategory category)
{
	questions.clear();



}

void MinigameTrivia::Update()
{
	char input = '\0';
	if (_kbhit()) input = _getch();

	if (input == '0')
	{
		if (currentState == TriviaGameState::Starting)
			nextScene = SceneType::MainMenu;
		else
		{
			currentState = TriviaGameState::Starting;
			system("cls");
			hideCursor();
		}
	}

	if (input == 'P' || input == 'p')
		isCheatMode = !isCheatMode;

	switch (currentState)
	{
	case TriviaGameState::Starting:
		break;
	case TriviaGameState::Playing:
		break;
	case TriviaGameState::Ending:
		break;
	default:
		break;
	}
}

void MinigameTrivia::Draw()
{
	goToCoordinates(1, 1);
	switch (currentState)
	{
	case TriviaGameState::Starting:
		cout << "\n";
		cout << "\tTRIVIA MINIGAME\n";
		cout << "\n";
		cout << "\tSelect a category and choose the\n";
		cout << "\tcorrect answer to earn points!\n";
		cout << "\n";
		cout << "\t1 - Gaming\n";
		cout << "\t2 - History\n";
		cout << "\t3 - Anime\n";
		cout << "\t4 - Geography\n";
		cout << "\t5 - Music\n";
		cout << "\n";
		cout << "\t0 - Exit\n";
		cout << "\n";
		cout << "\tPress P to toggle Cheat Mode\n";
		cout << "\t" << (isCheatMode ? "CHEAT MODE ON" : "               ") << "\n";
		break;
	case TriviaGameState::Playing:
		break;
	case TriviaGameState::Ending:
		break;
	default:
		break;
	}
}

SceneType MinigameTrivia::ShouldTransition()
{
	return nextScene;
}
