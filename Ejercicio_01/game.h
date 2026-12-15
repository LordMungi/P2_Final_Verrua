#pragma once
#include "scene.h"

class Game
{
private:

	bool isRunning;
	Scene* currentScene;

	void changeScene(SceneType scene);

public:

	Game();
	~Game();

	void run();

};