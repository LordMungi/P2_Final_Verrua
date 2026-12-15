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
	categoryName = "";
}

void MinigameTrivia::loadQuestions(TriviaCategory category)
{
	answeredCorrectly = 0;
	currentIndex = 0;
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
	}
	catch (const exception& e)
	{
		currentState = TriviaGameState::Starting;
	}


}

bool MinigameTrivia::nextQuestion(int index)
{
	system("cls");
	currentIndex = index;

	if (currentIndex >= questions.size())
		return false;
	else
	{
		random_device rd;
		mt19937 gen(rd());

		currentCorrectAnswer = questions[currentIndex].answers[questions[currentIndex].correctAnswer];
		shuffle(begin(questions[currentIndex].answers), end(questions[currentIndex].answers), gen);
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
				loadQuestions(TriviaCategory::Gaming);
				categoryName = "Gaming";
				break;
			case '2':
				loadQuestions(TriviaCategory::History);
				categoryName = "History";
				break;
			case '3':
				loadQuestions(TriviaCategory::Anime);
				categoryName = "Anime";
				break;
			case '4':
				loadQuestions(TriviaCategory::Geography);
				categoryName = "Geography";
				break;
			case '5':
				loadQuestions(TriviaCategory::Music);
				categoryName = "Music";
				break;
			}
			currentState = TriviaGameState::Playing;
			nextQuestion(0);
			system("cls");
		}

		break;
	case TriviaGameState::Playing:
	{
		if (input >= '1' && input <= '4')
		{
			if (questions[currentIndex].answers[input - 48 - 1] == currentCorrectAnswer)
				answeredCorrectly++;
			if (!nextQuestion(currentIndex + 1))
				currentState = TriviaGameState::Ending;
		}

		break;
	}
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
		cout << "\n";
		cout << "\tTRIVIA MINIGAME\n";
		cout << "\n";
		cout << "\tQuestion N-" << currentIndex << "\n";
		cout << "\n";
		cout << "\t" << questions[currentIndex].question << "\n";
		cout << "\n";

		for (int i = 0; i < 4; i++)
		{
			cout << "\t" << i + 1 << " " << (questions[currentIndex].answers[i] == currentCorrectAnswer && isCheatMode ? "+" : "-") << " ";
			cout << questions[currentIndex].answers[i] << "\n";
		}
		break;
	case TriviaGameState::Ending:
		cout << "\n";
		cout << "\tTRIVIA MINIGAME\n";
		cout << "\n";
		cout << "\tGame ended!\n";
		cout << "\tCategory: " <<  categoryName << "\n";
		cout << "\tAnswered Correctly: " << answeredCorrectly << "/" << questions.size() << "\n";
		cout << "\n";
		cout << "\tPress 0 to exit...\n";
		break;
	default:
		break;
	}
}

SceneType MinigameTrivia::ShouldTransition()
{
	return nextScene;
}
