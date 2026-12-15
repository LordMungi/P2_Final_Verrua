#pragma once
#include "scene.h"
#include <string>
#include <future>
#include <cpprest/http_client.h>
#include <cpprest/json.h>

using namespace web;
using namespace web::http;
using namespace web::http::client;

enum class DefinitionsGameState
{
	Starting,
	Loading,
	Answering,
	Ending
};

struct WordDefinition
{
	std::string word;
	std::string definition;
};

class MinigameDefinitions : public Scene
{
private:

	const int DEFINITION_COUNT = 5;

	bool isCheatMode;
	DefinitionsGameState currentState;
	
	std::future<WordDefinition> wordFuture;
	WordDefinition currentWord;
	int currentDefinition;
	int answeredCorrectly;

	bool spanishMode;

public:

	MinigameDefinitions();

	json::value fetchJson(const utility::string_t& url);
	std::future<WordDefinition> fetchWordAsync();
	std::string getAnswer();

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};