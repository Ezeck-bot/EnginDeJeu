#pragma once
#include "IScene.h"

class Menu : public homer::IScene {
public:
	virtual ~Menu() = default;

	virtual void Load() override;
private:
	int m_nombreTotalEnemyLevel = 4; // nombre total d'enemy à tuer pour finir le level
	int m_nombreTotalEnemyVisible = 2; // nombre d'enemy à afficher en même temps
	float m_spawnInterval = 3.0f; // temps entre chaque spawn d'enemy
};