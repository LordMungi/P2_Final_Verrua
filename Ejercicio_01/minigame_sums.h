#pragma once
#include "scene.h"
#include <concepts>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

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
	bool isHardMode;

public:

	MinigameSums();

	template <Number T>
	T getSumNumber();

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};

#include "minigame_sums.tpp"

