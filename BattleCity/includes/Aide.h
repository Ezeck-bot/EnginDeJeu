#pragma once
#include "IScene.h"

class Aide : public homer::IScene {
public:
	virtual ~Aide() = default;

	virtual void Load() override;
};