#include "BulletComponent.h"
#include "Engine.h"
#include "CollisionComponent.h"
#include "EnemyComponent.h"
#include "PlayerComponent.h"
#include "AnimationComponent.h"
#include "TiledComponent.h"

BulletComponent::BulletComponent(float speed, float lifetime) : m_speed(speed), m_lifetime(lifetime)
{
}

void BulletComponent::Start()
{
	m_animation = m_Entity->GetComponent<AnimationComponent>();

	homer::Entity* mapEntity = homer::Engine::Get()->world()->Find("Map");
	if (mapEntity != nullptr)
	{
		m_map = mapEntity->GetComponent<TiledComponent>();
	}
}

void BulletComponent::Update(float dt)
{
	if (m_Entity == nullptr) return;

	m_timer += dt;

	if (m_timer >= m_lifetime)
	{
		m_Entity->SetActive(false);
		return;
	}

	m_Entity->SetPositionX(m_Entity->GetX() + m_dirX * m_speed * dt);
	m_Entity->SetPositionY(m_Entity->GetY() + m_dirY * m_speed * dt);

	//colision map
	if (m_map != nullptr)
	{
		// true = les briques touchées sont détruites
		const TileType hitType = m_map->HitTiles(m_Entity->GetX(), m_Entity->GetY(), 6.0f, 7.0f, true);

		if (hitType != TileType::Empty)
		{
			m_Entity->SetActive(false);   // brique, béton, aigle ou bord : la balle s'arrête

			// si c'est l'aigle, on va à la scène de fin
			if (hitType == TileType::Eagle) {
				homer::Engine::Get()->world()->Load("Fin");
				return;
			}

			return;
		}
	}

	//Collision avec un ennemi ou le joueur
	homer::CollisionComponent* hit = homer::Engine::Get()->collision()->GetColliding(
		m_targetGroup,
		m_Entity->GetX(), m_Entity->GetY(),
		8.f, 8.f          // largeur/hauteur de ta balle
	);

	
	if (hit != nullptr)
	{
		// collision avec un ennemi ou le joueur et faire disparaître l'entité
		hit->OnCollision(m_Entity);

		// la balle disparaît
		m_Entity->SetActive(false);

		homer::Entity* target = hit->GetEntity();
		if (target != nullptr) {

			if (hit->GetTag() == "Player")
			{
				PlayerComponent* player = target->GetComponent<PlayerComponent>();
				if (player != nullptr)
					player->TakeDamage(1);
			}
			else {
				EnemyComponent* enemy = target->GetComponent<EnemyComponent>();
				if (enemy != nullptr)
					enemy->DieEnemy();
			}

		}
		
		return;
	}
}


void BulletComponent::Fire(float dirX, float dirY, const std::string& targetGroup)
{
	m_dirX = dirX;
	m_dirY = dirY;
	m_targetGroup = targetGroup;
	m_timer = 0.0f;
}
