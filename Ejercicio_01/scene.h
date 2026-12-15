#pragma once
#include "scenes.h"

class Scene
{
public:

	SceneType type;

	virtual void Update() = 0;
	virtual void Draw() = 0;
	virtual SceneType ShouldTransition() = 0;
};