#include "PlayerComponent.h"
#include "Engine.h"
#include "AnimationComponent.h"
#include "BulletComponent.h"

PlayerComponent::PlayerComponent()
{
}

PlayerComponent::~PlayerComponent()
{
    m_animation = nullptr;
}

void PlayerComponent::Start()
{
    homer::Entity* explosion = homer::Engine::Get()->world()->Find("Indestructible");
    if (explosion != nullptr)
    {
        explosion->SetPositionX(m_Entity->GetX());
        explosion->SetPositionY(m_Entity->GetY());

        AnimationComponent* anim = explosion->GetComponent<AnimationComponent>();
        if (anim != nullptr)
            anim->Play("indestructible", false);

        explosion->SetActive(true);
    }
}

void PlayerComponent::Update(float dt)
{
}

void PlayerComponent::TakeDamage(int damage)
{

    m_numberOfDeaths += damage;

	//jouer animation de mort du player
    homer::Entity* explosion = homer::Engine::Get()->world()->Find("Explosion");
    if (explosion != nullptr)
    {
        explosion->SetPositionX(m_Entity->GetX());
        explosion->SetPositionY(m_Entity->GetY());

        AnimationComponent* anim = explosion->GetComponent<AnimationComponent>();
        if (anim != nullptr)
            anim->Play("explosion", false);

        explosion->SetActive(true);
    }

    if (m_numberOfDeaths >= m_maxLife)
    {
        homer::Engine::Get()->world()->Load("Fin");
        return;
    }

    OnLifePlayerChanged.Invoke(m_maxLife - m_numberOfDeaths); // on notifie le GameHUD de vie du player restant

	SpawnOriginel(330, 550); //réapparition du player à la position de départ
}

void PlayerComponent::SpawnOriginel(int x, int y)
{
	m_Entity->SetPositionX(x);
	m_Entity->SetPositionY(y);
	m_Entity->SetActive(true);
}
