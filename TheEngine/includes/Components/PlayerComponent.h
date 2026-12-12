#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include "Observer.h"

class AnimationComponent;

//Le PlayerComponent est un composant qui représente le joueur dans le jeu. 
// Cela signifie qu'il peut être mis à jour à chaque frame et qu'il peut recevoir des notifications d'événements de collision de balle.
class PlayerComponent: public homer::Component, public homer::IUpdatable {
public:
    PlayerComponent();
    ~PlayerComponent();

    virtual void Start() override;
    virtual void Update(float dt) override;
	void TakeDamage(int damage); // appelé par le CollisionComponent quand le player est touché par une balle
	void SpawnOriginel(int x, int y); // appelé par les niveau pour positionner le player à sa position de départ

    homer::Subject<int> OnLifePlayerChanged;

private:

    AnimationComponent* m_animation = nullptr;
    int m_numberOfDeaths = 0;
	int m_maxLife = 4;
};