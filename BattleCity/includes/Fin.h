#pragma once
#include "IScene.h"

class Fin : public homer::IScene {
public:
	virtual ~Fin() = default;

	virtual void Load() override;
};