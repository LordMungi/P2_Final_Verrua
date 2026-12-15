#pragma once
#include "scene.h"

enum class SumGameState
{
	Starting,
	Playing,
	Ending
};

class MinigameSums : public Scene
{
private:

	SumGameState currentState;

public:

	MinigameSums();

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};