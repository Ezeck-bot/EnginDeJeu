#pragma once
#include "BulletComponent.h"

class AtlasComponent;
class TiledComponent;
class AnimationComponent;

//Class qui gère le player, les entrées clavier et la gestion des balles
class ControllerComponent : public homer::Component, public homer::IUpdatable {
public:
	ControllerComponent();

	virtual ~ControllerComponent();

	virtual void Start() override;
	virtual void Update(float dt) override;

	//la pool de mes balles, je peux en tirer plusieurs à la fois
	void RegisterBullet(homer::Entity* bullet);
	homer::Entity* FindFreeBullet() const; //cherche si une balle est vide inactif dans la pool pour l'utiliser

	void setFrameBullet(const char* frameName); //enfonction de la direction du player, la balle change de frame

private:
	AtlasComponent* m_atlas = nullptr;
	AnimationComponent* m_animation = nullptr;
	TiledComponent* m_map = nullptr;

	//pool bullet
	std::vector<homer::Entity*> m_bullets;

	//position de base, le player regarde en haut
	float m_dirX = 0.0f;
	float m_dirY = -1.0f;

	size_t m_musicId = 0;
	size_t m_soundId = 0;

	//volume audio
	int m_volumeBase = 100;
	int m_currentVolume;
};