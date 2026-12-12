#include "CollisionComponent.h"
#include "Collision.h"
#include "Engine.h"
#include "Entity.h"

namespace homer {

	homer::CollisionComponent::CollisionComponent(const std::string& tag, float w, float h) : m_tag(tag), m_w(w), m_h(h)
	{
	}

	void homer::CollisionComponent::Start()
	{
		// On s'enregistre dans le service de collisions
		Engine::Get()->collision()->Register(this);
	}

	void homer::CollisionComponent::Destroy()
	{
		// On se désenregistre
		Engine::Get()->collision()->Unregister(this);
	}

	void homer::CollisionComponent::OnCollision(Entity* other)
	{

		//desactiver l'enemy/player si il y a une collision avec la balle
		if (m_Entity != nullptr)
		{
			m_Entity->SetActive(false);
		}
	}

	float CollisionComponent::GetX() const
	{
		return m_Entity ? m_Entity->GetX() : 0.f;
	}

	float CollisionComponent::GetY() const
	{
		return m_Entity ? m_Entity->GetY() : 0.f;
	}

	bool CollisionComponent::IsActive() const
	{
		return m_Entity != nullptr && m_Entity->IsActive();
	}
}


