#pragma once
#include "scene.h"
#include <concepts>
#include <cstdlib>
#include <chrono>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

enum class SumGameState
{
	Starting,
	Playing,
	Answering,
	Ending
};

class MinigameSums : public Scene
{
private:

	const int CALCULATED_RESULTS = 3;
	const int VALUES_PER_SEQUENCE = 5;
	const int NUMBER_MIN_VALUE = -10;
	const int NUMBER_MAX_VALUE = 10;
	const int WAIT_PER_VALUE = 1;

	float currentSum;
	float currentNumber;
	float numbersShown;

	float answeredCorrectly;
	float timesAnswered;

	std::chrono::steady_clock::time_point lastNumTime;

	SumGameState currentState;
	bool isHardMode;
	bool isCheatMode;

public:

	MinigameSums();

	template <Number T>
	T getSumNumber();
	
	float getAnswer();
	void startSum();

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};

#include "minigame_sums.tpp"

