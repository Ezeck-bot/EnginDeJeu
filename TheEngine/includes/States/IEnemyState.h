#pragma once

class EnemyComponent;

class IEnemyState
{
public:
	virtual ~IEnemyState() = default;

	virtual void OnEnter(EnemyComponent* enemy) = 0;
	virtual void Execute(EnemyComponent* enemy, float dt) = 0;
	virtual void OnExit(EnemyComponent* enemy) = 0;
};