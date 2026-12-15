#pragma once
#include "scene.h"

class MainMenu : public Scene
{
public:

	MainMenu();

	void Update() override;
	void Draw() override;
	SceneType ShouldTransition() override;
};