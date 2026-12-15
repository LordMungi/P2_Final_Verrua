#pragma once
#include <vector>
#include "scene.h"

enum class TriviaGameState
{
	Starting,
	Playing,
	Ending,
};

enum class TriviaCategory
{
	Gaming,
	History,
	Anime,
	Geography,
	Music
};

struct TriviaQuestion
{
	std::string question;
	std::string answers[4];
	int correctAnswer;
};

class MinigameTrivia : public Scene
{
private:

	TriviaGameState currentState;
	bool isCheatMode;

	std::vector<TriviaQuestion> questions;

public:

	MinigameTrivia();

	void LoadQuestions(TriviaCategory category);

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};