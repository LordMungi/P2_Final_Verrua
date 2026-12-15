#include "minigame_trivia.h"
#include <conio.h>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <random>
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

	string path = "questions/";
	switch (category)
	{
	case TriviaCategory::Gaming:
		path += "gaming";
		break;
	case TriviaCategory::History:
		path += "history";
		break;
	case TriviaCategory::Anime:
		path += "anime";
		break;
	case TriviaCategory::Geography:
		path += "geography";
		break;
	case TriviaCategory::Music:
		path += "music";
		break;
	}
	path += "/";

	try
	{
		for (const auto& file : filesystem::recursive_directory_iterator(path))
		{
			if (file.is_regular_file() && file.path().extension() == ".ask")
			{
				ifstream inputStream(file.path(), ios::in | ios::binary);
				if (!inputStream.is_open())
					throw runtime_error("Couldn't open the file for reading!");

				TriviaQuestion q;
				inputStream.read((char*)&q, sizeof(TriviaQuestion));
				questions.push_back(q);
			}
		}

		random_device rd;
		mt19937 gen(rd());
		shuffle(questions.begin(), questions.end(), gen);

		system("cls");
		for (auto q : questions)
		{
			cout << "\n";
			cout << "\t" << q.question << "\n";
			cout << "\n";

			string correctAnswerText = q.answers[q.correctAnswer];
			shuffle(begin(q.answers), end(q.answers), gen);

			for (int i = 0; i < 4; i++)
			{
				cout << "\t" << (q.answers[i] == correctAnswerText ? "+" : "-") << " ";
				cout << q.answers[i] << "\n";
			}
			cout << "\n";
		}
		system("pause");
	}
	catch (const exception& e)
	{
		currentState = TriviaGameState::Starting;
	}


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
		if (input >= '1' && input <= '5')
		{
			switch (input)
			{
			case '1':
				LoadQuestions(TriviaCategory::Gaming);
				break;
			case '2':
				LoadQuestions(TriviaCategory::History);
				break;
			case '3':
				LoadQuestions(TriviaCategory::Anime);
				break;
			case '4':
				LoadQuestions(TriviaCategory::Geography);
				break;
			case '5':
				LoadQuestions(TriviaCategory::Music);
				break;
			}
			currentState = TriviaGameState::Playing;
			system("cls");
		}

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
