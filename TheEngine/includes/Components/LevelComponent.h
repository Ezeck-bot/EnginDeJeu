#pragma once
#include "Component.h"
#include "Observer.h"

//Le LevelComponent est un composant qui gère le niveau du jeu, y compris le nombre d'ennemis, les points de spawn et la logique de spawn des ennemis.
class LevelComponent : public homer::Component, public homer::IUpdatable {
public:
	//nombre enemy du level
	//Max d'enemy à afficher en même temps
	//Le temps entre chaque spawn d'enemy
	LevelComponent(int nombreTotalEnemyLevel, int nombreTotalEnemyVisible, float spawnInterval = 2.0f);

	~LevelComponent() = default;

	virtual void Update(float dt) override;

	void RegisterEnemy(homer::Entity* enemy);    // la scène fournit les ennemy, mon pool
	void AddSpawnPoint(float x, float y); //les points de spawn pour les ennemy
	void OnEnemyKilled(); // appelé par le state DeadState quand un enemy est tué

	int NumberEnemyEnVie() const; // retourne le nombre d'enemy vivant en direct
	homer::Entity* FindFreeEnemy() const; // retourne si un enemy est inactif pour le réutiliser
	bool IsSpawnPointBusy(float x, float y) const; //vérifie si un point de spawn est occupé par un enemy vivant ou le player

	homer::Subject<int> OnNumberEnemyChanged;

private:
	int m_nombreTotalEnemyLevel; // nombre total d'enemy à tuer pour finir le level
	int m_nombreTotalEnemyVisible; // nombre d'enemy à afficher en même temps
	float m_spawnInterval; // temps entre chaque spawn d'enemy

	std::vector<homer::Entity*> m_enemies; // pool d'enemy
	std::vector<std::pair<float, float>> m_spawnPoints; // liste des points de spawn

	float m_timeSinceLastSpawn = 0.0f;
	int nombreTotalEnemyDead = 0; //nombre d'enemy tués par le player
	bool m_levelFinished = false; // indique si le level est terminé (tous les ennemis ont été tués)
	size_t m_prochainPointDeSpawn = 0; // compteur du prochain point de spawn à utiliser

	float m_timeOfAnimation = 0.0f;
};