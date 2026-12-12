#pragma once
#include "IScene.h"

class Niveau2 : public homer::IScene {
public:
	virtual ~Niveau2() = default;

	virtual void Load() override;

private:
	int m_nombreTotalEnemyLevel = 14; // nombre total d'enemy à tuer pour finir le level
	int m_nombreTotalEnemyVisible = 4; // nombre d'enemy à afficher en même temps
	float m_spawnInterval = 2.0f; // temps entre chaque spawn d'enemy
};