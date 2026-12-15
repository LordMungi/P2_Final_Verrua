#include "minigame_definitions.h"
#include <iostream>
#include "AwesomeLibrary.h"

using namespace std;
using namespace web;
using namespace web::http;
using namespace web::http::client;

MinigameDefinitions::MinigameDefinitions()
{
	system("cls");
	type = SceneType::MinigameDefinitions;
	nextScene = SceneType::MinigameDefinitions;
	hideCursor();

	isCheatMode = false;
	currentState = DefinitionsGameState::Starting;
}

json::value MinigameDefinitions::fetchJson(const utility::string_t& url)
{
	http_client client(url);
	http_response response = client.request(methods::GET).get();

	if (response.status_code() == status_codes::OK)
	{
		return response.extract_json().get();
	}

	return json::value::null();
}

std::future<WordDefinition> MinigameDefinitions::fetchWordAsync()
{
	bool isSpanish = spanishMode;

	return async(launch::async, [this, isSpanish]() -> WordDefinition
		{
			while (true)
			{
				try
				{
					utility::string_t wordUrl = U("https://random-word-api.herokuapp.com/word");
					if (isSpanish) wordUrl += U("?lang=es");

					json::value wordJson = fetchJson(wordUrl);
					if (!wordJson.is_array() || wordJson.size() == 0) continue;

					utility::string_t rawWord = wordJson[0].as_string();

					utility::string_t dictUrl = U("https://api.dictionaryapi.dev/api/v2/entries/");
					dictUrl += isSpanish ? U("es/") : U("en/");
					dictUrl += rawWord;

					json::value dictJson = fetchJson(dictUrl);
					if (!dictJson.is_array() || dictJson.size() == 0) continue;

					auto meanings = dictJson[0][U("meanings")];
					if (!meanings.is_array() || meanings.size() == 0) continue;

					auto definitions = meanings[0][U("definitions")];
					if (!definitions.is_array() || definitions.size() == 0) continue;

					utility::string_t rawDef = definitions[0][U("definition")].as_string();

					return {
						utility::conversions::to_utf8string(rawWord),
						utility::conversions::to_utf8string(rawDef)
					};
				}
				catch (const std::exception&)
				{
					std::this_thread::sleep_for(std::chrono::milliseconds(200));
				}
			}
		});
}

std::string MinigameDefinitions::getAnswer()
{
	string answer;
	bool isValid = true;
	do
	{
		goToCoordinates(1, 1);
		cout << "\n";
		cout << "\tDEFINITIONS MINIGAME\n";
		cout << "\n";
		cout << "\tDefinition: \n";
		cout << "\t" << currentWord.definition << "\n\n";
		if (isCheatMode) cout << "\tWord: " << currentWord.word << "\n";
		else cout << "                                    \n";
		cout << "\n" << (isValid ? "\n" : "\tInvalid answer!\n");
		cout << "\tANSWER: ";

		cin >> answer;
		if (!cin)
		{
			cin.clear();
			cin.ignore(1000, '\n');
			isValid = false;
		}
		else
			isValid = true;

		system("cls");
	} while (!isValid);
	return answer;
}


void MinigameDefinitions::Update()
{
	char input = '\0';
	if (_kbhit()) input = _getch();

	if (input == '0')
	{
		if (currentState == DefinitionsGameState::Starting)
			nextScene = SceneType::MainMenu;
		else
		{
			currentState = DefinitionsGameState::Starting;
			system("cls");
			hideCursor();
			timesAnswered = 0;
			answeredCorrectly = 0;
		}
	}

	if (input == 'P' || input == 'p')
		isCheatMode = !isCheatMode;

	switch (currentState)
	{
	case DefinitionsGameState::Starting:
	{
		if (input == '1' || input == '2')
		{
			if (input == '1')
				spanishMode = true;
			else
				spanishMode = false;
			currentState = DefinitionsGameState::Loading;
			system("cls");
			wordFuture = fetchWordAsync();
		}
		break;
	}
	case DefinitionsGameState::Loading:
		if (wordFuture.valid() && wordFuture.wait_for(chrono::milliseconds(0)) == future_status::ready)
		{
			currentWord = wordFuture.get();
			currentState = DefinitionsGameState::Answering;
			system("cls");
		}

		break;
	case DefinitionsGameState::Answering:
	{
		if (getAnswer() == currentWord.word)
			answeredCorrectly++;
		timesAnswered++;

		if (timesAnswered >= DEFINITION_COUNT)
		{
			currentState = DefinitionsGameState::Ending;
			system("cls");
		}
		else
		{
			wordFuture = fetchWordAsync();
			system("cls");
			currentState = DefinitionsGameState::Loading;
		}
		break;
	}
	case DefinitionsGameState::Ending:
		break;
	default:
		break;
	}
}

void MinigameDefinitions::Draw()
{
	goToCoordinates(1, 1);
	switch (currentState)
	{
	case DefinitionsGameState::Starting:
		cout << "\n";
		cout << "\tDEFINITIONS MINIGAME\n";
		cout << "\n";
		cout << "\tGet a random definition and guess\n";
		cout << "\tthe word its describing!\n";
		cout << "\n";
		cout << "\t1 - Spanish\n";
		cout << "\t2 - English\n";
		cout << "\n";
		cout << "\t0 - Exit\n";
		cout << "\n";
		cout << "\tPress P to toggle Cheat Mode\n";
		cout << "\t" << (isCheatMode ? "CHEAT MODE ON" : "               ") << "\n";
		break;
	case DefinitionsGameState::Loading:
		cout << "\n";
		cout << "\tDEFINITIONS MINIGAME\n";
		cout << "\n";
		cout << "\tLoading.";
		for (int i = 0; i < time(0) % 3; i++) cout << ".";
		cout << "      \n";
		break;
	case DefinitionsGameState::Answering:
		break;
	case DefinitionsGameState::Ending:
		cout << "\n";
		cout << "\tDEFINITIONS MINIGAME\n";
		cout << "\n";
		cout << "\tGame ended!\n";
		cout << "\tLanguage: " << (spanishMode ? "SPANISH" : "ENGLISH") << "\n";
		cout << "\tAnswered Correctly: " << answeredCorrectly << "/" << DEFINITION_COUNT << "\n";
		cout << "\n";
		cout << "\tPress 0 to exit...\n";
	break;	default:
		break;
	}
}

SceneType MinigameDefinitions::ShouldTransition()
{
	return nextScene;
}
