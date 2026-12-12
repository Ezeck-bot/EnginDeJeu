#pragma once
#include <string>
#include "Component.h"
#include "IUpdatable.h"

class TiledComponent;
class AnimationComponent;

//Bullet composant est un component qui represente la dans le jeu
class BulletComponent : public homer::Component, public homer::IUpdatable {
public:
	BulletComponent(float speed = 300.0f, float lifetime = 1.0f);

	virtual void Start() override;
	virtual void Update(float dt) override;

	void Fire(float dirX, float dirY, const std::string& targetGroup);
private:
	TiledComponent* m_map = nullptr;
	AnimationComponent* m_animation = nullptr;

	//permet à la balle de savoir si elle touche un ennemi, le player ou un mur
	std::string m_targetGroup = "Enemy";
	float m_dirX = 0.0f;
	float m_dirY = 0.0f;
	float m_speed;
	float m_lifetime;      // durée de vie maximale
	float m_timer = 0.0f;
};