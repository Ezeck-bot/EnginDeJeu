#pragma once
#include <map>
#include <string>
#include "IEnemyState.h"
#include "BulletComponent.h"

class AtlasComponent;
class BulletComponent;
class AnimationComponent;
class TiledComponent;

//Le EnemyComponent est un composant qui représente un ennemi dans le jeu
class EnemyComponent : public homer::Component, public homer::IUpdatable {
public:
	EnemyComponent();

	virtual ~EnemyComponent();

	virtual void Start() override;
	virtual void Update(float dt) override;

	//Changer l'état de l'ennemi
	void ChangeState(const std::string& state);

	//Fonctions internes à l'ennemi
	bool MoveEnemy(float dt); //Les deplacement de l'enemi
	bool IsBlockedAheadEnemy(float dt) const; //sert à savoir si l'enemi est bloquer pour qu'il change de mouvement
	void ChooseNewDirectionEnemy(); //fonction qui choisis une direction aléatoire entre haut, bas, gauche, droite
	void FaceDirectionEnemy(float dirX, float dirY); //change la direction de l'image de l'image pour que cela feat avec la direction de l'enemie
	bool CanShootEnemy() const; //fonction qui regarde le si l'enemie peut tirer en regardant le timer et si on a une balle de disponible dans la pool
	void ShootEnemy(); //si je peux tirer je tire en prenons en compte la position du player

	// appelées de l'extérieur
	void SetBullet(homer::Entity* bullet);
	void RespawnEnemy(float x, float y); //fonction qui fait reapparatire l'enemie en renitialisant ses valeurs et mettant son etat à spawn
	void DieEnemy(); //fonction qui change le state de l'enemi s'il est touché par une balle en dead

private:
	AtlasComponent* m_atlas = nullptr;
	AnimationComponent* m_animation = nullptr;
	TiledComponent* m_map = nullptr;
	homer::Entity* m_bullet = nullptr;

	//Direction de déplacement de l'ennemi
	float m_dirX = 0.0f;
	float m_dirY = 1.0f;
	float m_speed = 60.0f;
	float m_shootTimer = 0.0f;
	float m_shootCooldown = 1.0f;

	//Map contenant tous les états de l'ennemi
	std::map<std::string, IEnemyState*> m_states;
	//State courant de l'ennemi
	IEnemyState* m_currentState = nullptr;
};