#pragma once
#include <vector>
#include <string>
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
	char question[64];
	char answers[4][16];
	int correctAnswer;
};

class MinigameTrivia : public Scene
{
private:

	TriviaGameState currentState;
	bool isCheatMode;

	int currentIndex;
	std::string currentCorrectAnswer;
	std::string categoryName;

	int answeredCorrectly;

	std::vector<TriviaQuestion> questions;

public:

	MinigameTrivia();

	void loadQuestions(TriviaCategory category);
	bool nextQuestion(int index);

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};