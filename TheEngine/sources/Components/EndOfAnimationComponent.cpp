#include "EndOfAnimationComponent.h"
#include "AnimationComponent.h"
#include "Entity.h"

void EndOfAnimationComponent::Start()
{
	m_animation = m_Entity->GetComponent<AnimationComponent>();
}

void EndOfAnimationComponent::Update(float dt)
{
	if (m_Entity == nullptr || m_animation == nullptr)
	{
		return;
	}

	// l'animation (sans boucle) est terminée : l'explosion disparaît
	if (!m_animation->IsPlaying())
	{
		m_Entity->SetActive(false);
	}
}
