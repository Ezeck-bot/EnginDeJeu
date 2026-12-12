#pragma once
#include "Component.h"
#include "IUpdatable.h"

class AnimationComponent;

class EndOfAnimationComponent : public homer::Component, public homer::IUpdatable {
public:

	virtual void Start() override;
	virtual void Update(float dt) override;
private:
	AnimationComponent* m_animation = nullptr;
};