#pragma once
#include "IEnemyState.h"

class SpawnState : public IEnemyState {
public:
	virtual void OnEnter(EnemyComponent* enemy) override;
	virtual void Execute(EnemyComponent* enemy, float dt) override;
	virtual void OnExit(EnemyComponent* enemy) override;
};