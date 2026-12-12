#include "DeadState.h"
#include "EnemyComponent.h"
#include "LevelComponent.h"
#include "AnimationComponent.h"

void DeadState::OnEnter(EnemyComponent* enemy)
{
    homer::Entity* self = enemy->GetEntity();
    if (self == nullptr)
        return;

    homer::Entity* explosion = homer::Engine::Get()->world()->Find("Explosion");
    if (explosion != nullptr)
    {
        explosion->SetPositionX(self->GetX());
        explosion->SetPositionY(self->GetY());

        AnimationComponent* anim = explosion->GetComponent<AnimationComponent>();
        if (anim != nullptr)
            anim->Play("explosion", false);

        explosion->SetActive(true);
    }

    //SFX
    m_soundId = homer::Engine::Get()->audio()->LoadSound("Assets/Audio/faaah.mp3");
    homer::Engine::Get()->audio()->PlaySFX(m_soundId, 0);

	//On notifie au LevelComponent que l'enemy est mort pour mettre à jour le nombre d'enemy tués
    homer::Entity* levelEntity = homer::Engine::Get()->world()->Find("Level");
    if (levelEntity != nullptr)
    {
        LevelComponent* level = levelEntity->GetComponent<LevelComponent>();
        if (level != nullptr) level->OnEnemyKilled();
    }
	enemy->GetEntity()->SetActive(false);

}

void DeadState::Execute(EnemyComponent* enemy, float dt)
{
}

void DeadState::OnExit(EnemyComponent* enemy)
{
}
