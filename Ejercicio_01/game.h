#pragma once
#include "scene.h"

class Game
{
private:

	Scene* currentScene;

	void changeScene(SceneType scene);

public:

	Game();

	void run();

};