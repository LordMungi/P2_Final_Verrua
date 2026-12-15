#pragma once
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

class MinigameTrivia : public Scene
{
private:

	TriviaGameState currentState;
	bool isCheatMode;

public:

	MinigameTrivia();

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};