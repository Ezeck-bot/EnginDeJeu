#pragma once
#include "IEnemyState.h"

class DeadState : public IEnemyState {
public:
	virtual void OnEnter(EnemyComponent* enemy) override;
	virtual void Execute(EnemyComponent* enemy, float dt) override;
	virtual void OnExit(EnemyComponent* enemy) override;

private:
		size_t m_soundId = 0;
};