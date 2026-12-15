#include "minigame_sums.h"
#include <conio.h>
#include <iostream>
#include "AwesomeLibrary.h"

using namespace std;

MinigameSums::MinigameSums()
{
	system("cls");
	type = SceneType::MinigameSums;
	nextScene = SceneType::MinigameSums;
	hideCursor();
	currentState = SumGameState::Starting;
}

void MinigameSums::Update()
{
	char input = '\0';
	if (_kbhit()) input = _getch();

	if (input == '0')
		nextScene = SceneType::MainMenu;

	switch (currentState)
	{
	case SumGameState::Starting:
	{
		if (input == '1' || input == '2')
		{
			if (input == '1')
				isHardMode = false;
			else
				isHardMode = true;

			system("cls");
			currentState = SumGameState::Playing;
		}
		break;
	}
	case SumGameState::Playing:
		if (!isHardMode)
			cout << getSumNumber<int>() << " ";
		else
			cout << getSumNumber<float>() << " ";

		system("pause");
		break;
	case SumGameState::Ending:
		break;
	default:
		break;
	}

}

void MinigameSums::Draw()
{
	goToCoordinates(1, 1);
	switch (currentState)
	{
	case SumGameState::Starting:
		cout << "\n";
		cout << "\tSUMS MINIGAME\n";
		cout << "\n";
		cout << "\tRemember the numbers showing on\n";
		cout << "\tscreen and return the result of\n";
		cout << "\ttheir sum.\n";
		cout << "\n";
		cout << "\t1 - NORMAL mode\n";
		cout << "\t2 - HARD mode\n";
		cout << "\t0 - Exit\n";
		break;
	case SumGameState::Playing:
		break;
	case SumGameState::Ending:
		break;
	default:
		break;
	}
}

SceneType MinigameSums::ShouldTransition()
{
	return nextScene;
}
