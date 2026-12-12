#include "LevelComponent.h"
#include "Engine.h"
#include "EnemyComponent.h"
#include "AnimationComponent.h"

LevelComponent::LevelComponent(int nombreTotalEnemyLevel, int nombreTotalEnemyVisible, float spawnInterval)
	: m_nombreTotalEnemyLevel(nombreTotalEnemyLevel),
	  m_nombreTotalEnemyVisible(nombreTotalEnemyVisible),
	  m_spawnInterval(spawnInterval),
	  m_timeSinceLastSpawn(spawnInterval)
{
}

void LevelComponent::Update(float dt)
{

	if (m_levelFinished)
	{
		homer::Engine::Get()->world()->LoadNext(); //je vais à la scène suivante
		return;
	}

	//si le nombre total d'enemy mort est inferieur au nombre total d'enemy du level
	//et si le nombre d'enemy vivant dans am pool est inferieur au nombre d'enemy visible
	//et si j'ai un points de spawn libre
	if (nombreTotalEnemyDead < m_nombreTotalEnemyLevel && NumberEnemyEnVie() < m_nombreTotalEnemyVisible && !m_spawnPoints.empty())
	{

		m_timeSinceLastSpawn += dt;

		//si le temps écoulé depuis le dernier spawn est supérieur ou égal à l'intervalle de spawn
		if (m_timeSinceLastSpawn >= m_spawnInterval)
		{
			// je récupère le point de spawn suivant en utilisant l'opérateur modulo pour boucler sur les points de spawn disponibles
			const auto& point = m_spawnPoints[m_prochainPointDeSpawn % m_spawnPoints.size()];
			homer::Entity* enemy = FindFreeEnemy(); //je récupère un enemy libre dans la pool

			if (enemy != nullptr && !IsSpawnPointBusy(point.first, point.second))
			{
				EnemyComponent* comp = enemy->GetComponent<EnemyComponent>();
				if (comp != nullptr)
				{
					//avant de faire apparaitre l'enemy, je joue une animation d'apparition à la position du point de spawn
					m_timeOfAnimation += dt;

					comp->RespawnEnemy(point.first, point.second);
					m_prochainPointDeSpawn++;
					m_timeSinceLastSpawn = 0.0f;

				}
			}
		}
	}

	//si le nombre total d'enemy mort est égal au nombre total d'enemy du level
	if (nombreTotalEnemyDead >= m_nombreTotalEnemyLevel)
	{
		//si le nombre d'enemy vivant dans la pool est égal à 0
		if (NumberEnemyEnVie() == 0)
		{
			m_levelFinished = true; //le level est terminé
		}
	}
}

//enregistre un enemy dans la pool d'enemy
void LevelComponent::RegisterEnemy(homer::Entity* enemy)
{
	if (enemy != nullptr) m_enemies.push_back(enemy);
}

//ajoute un point de spawn pour les ennemy
void LevelComponent::AddSpawnPoint(float x, float y)
{
	m_spawnPoints.push_back({ x, y });
}

// appelé par le state DeadState quand un enemy est tué et augmente le compteur d'enemy tué
void LevelComponent::OnEnemyKilled()
{
	nombreTotalEnemyDead++;
	OnNumberEnemyChanged.Invoke(m_nombreTotalEnemyLevel - nombreTotalEnemyDead); // on notifie le GameHUD du nombre d'ennemis restants à tuer
}

// retourne le nombre d'enemy vivant en direct
int LevelComponent::NumberEnemyEnVie() const
{
	int cmpt = 0;
	for (homer::Entity* e : m_enemies) {

		if (e->IsActive()) {
			cmpt++;
		}
	}
	return cmpt;
}

// retourne si un enemy est inactif pour le réutiliser
homer::Entity* LevelComponent::FindFreeEnemy() const
{
	for (homer::Entity* e : m_enemies) {
		if (!e->IsActive()) {
			return e;
		}
	}
	return nullptr;
}

bool LevelComponent::IsSpawnPointBusy(float x, float y) const
{
	return homer::Engine::Get()->collision()->GetColliding("Player", x, y, 32.0f, 32.0f) != nullptr
		|| homer::Engine::Get()->collision()->GetColliding("Enemy", x, y, 32.0f, 32.0f) != nullptr;
}
