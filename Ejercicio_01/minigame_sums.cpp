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
	isCheatMode = false;
}

void MinigameSums::Update()
{
	char input = '\0';
	if (_kbhit()) input = _getch();

	if (input == '0')
		nextScene = SceneType::MainMenu;

	if (input == 'P' || input == 'p')
		isCheatMode = !isCheatMode;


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
			lastNumTime = chrono::steady_clock::now() - chrono::seconds(WAIT_PER_VALUE);
			currentSum = 0;
		}
		break;
	}
	case SumGameState::Playing:
	{
		chrono::steady_clock::time_point now = chrono::steady_clock::now();

		if (chrono::duration<float>(now - lastNumTime).count() >= WAIT_PER_VALUE)
		{
			if (!isHardMode)
				currentNumber = getSumNumber<int>();
			else
				currentNumber = getSumNumber<float>();
			currentSum += currentNumber;
			lastNumTime = now;
		}
		break;
	}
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
		cout << "\n";
		cout << "\tPress P to toggle Cheat Mode\n";
		cout << "\t" << (isCheatMode ? "CHEAT MODE ON" : "               ") << "\n";
		break;
	case SumGameState::Playing:
		cout << "\n";
		cout << "\tSUMS MINIGAME\n";
		cout << "\n";
		cout << "\t" << (currentNumber >= 0 ? "+" : "") << currentNumber << "                       \n";
		cout << "\n";
		if (isCheatMode) cout << "\tSum: " << currentSum << "\n";
		else cout << "                                    ";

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
