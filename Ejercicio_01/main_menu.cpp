#include "main_menu.h"
#include <conio.h>
#include <iostream>
#include "AwesomeLibrary.h"

using namespace std;

MainMenu::MainMenu()
{
	system("cls");
	type = SceneType::MainMenu;
	nextScene = SceneType::MainMenu;
	hideCursor();
}

void MainMenu::Update()
{
	if (_kbhit())
	{
		char input = _getch();

		switch (input)
		{
		case '1':
			nextScene = SceneType::MinigameSums;
			break;
		case '2':
			nextScene = SceneType::MinigameTrivia;
			break;
		case '3':
			nextScene = SceneType::MinigameDefinitions;
			break;
		case '0':
			nextScene = SceneType::Exit;
			break;
		default:
			break;
		}
	}
}

void MainMenu::Draw()
{
	goToCoordinates(1, 1);
	cout << "\n";
	cout << "\tFUN MINIGAMES\n";
	cout << "\n";
	cout << "\t1 - Sums\n";
	cout << "\t2 - Trivia\n";
	cout << "\t3 - Definitions\n";
	cout << "\n";
	cout << "\t0 - Exit\n";
}

SceneType MainMenu::ShouldTransition()
{
	return nextScene;
}
