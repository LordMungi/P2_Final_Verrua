#pragma once
#include "scene.h"

class MainMenu : public Scene
{
private:

	SceneType nextScene;

public:

	MainMenu();

	// Inherited via Scene
	void Update() override;
	void Draw() override;

	// Inherited via Scene
	SceneType ShouldTransition() override;
};