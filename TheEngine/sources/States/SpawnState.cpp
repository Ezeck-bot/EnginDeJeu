#include "SpawnState.h"
#include "EnemyComponent.h"
#include "LevelComponent.h"
#include "AnimationComponent.h"

void SpawnState::OnEnter(EnemyComponent* enemy)
{
}

void SpawnState::Execute(EnemyComponent* enemy, float dt)
{
	enemy->ChangeState("wander");
}

void SpawnState::OnExit(EnemyComponent* enemy)
{
}
