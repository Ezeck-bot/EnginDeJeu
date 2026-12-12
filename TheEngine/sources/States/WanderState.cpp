#include "WanderState.h"
#include "EnemyComponent.h"
#include "AnimationComponent.h"

void WanderState::OnEnter(EnemyComponent* enemy)
{
    homer::Entity* self = enemy->GetEntity();
    if (self == nullptr)
        return;

    homer::Entity* spawnEffect = homer::Engine::Get()->world()->Find("SpawnEffect");
    if (spawnEffect != nullptr)
    {
        spawnEffect->SetPositionX(self->GetX());
        spawnEffect->SetPositionY(self->GetY());

        AnimationComponent* anim = spawnEffect->GetComponent<AnimationComponent>();
        if (anim != nullptr)
            anim->Play("spawnEffect", false);

        spawnEffect->SetActive(true);
    }
}

void WanderState::Execute(EnemyComponent* enemy, float dt)
{
    m_turnTimer += dt;

    if (m_turnTimer >= m_turnDelay)
    {
        enemy->ChooseNewDirectionEnemy();
        ResetTurnDelay();
    }

    //direction aléatoire
    if (!enemy->MoveEnemy(dt))
    {
        enemy->ChooseNewDirectionEnemy();
        ResetTurnDelay();
    }

    //je gère le tire ici car je veux mes enemies puissent tiré en plein mouvement
    if (enemy->CanShootEnemy())
    {
        enemy->ShootEnemy();
    }
}

void WanderState::OnExit(EnemyComponent* enemy)
{
}

void WanderState::ResetTurnDelay()
{
	
	m_turnTimer = 0.0f;
}
