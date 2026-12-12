#pragma once
#include "IEnemyState.h"

class WanderState : public IEnemyState {
public:
	virtual void OnEnter(EnemyComponent* enemy) override;
	virtual void Execute(EnemyComponent* enemy, float dt) override;
	virtual void OnExit(EnemyComponent* enemy) override;

private:
	void ResetTurnDelay();

	float m_turnTimer = 0.0f;
	float m_turnDelay = 2.0f;
};