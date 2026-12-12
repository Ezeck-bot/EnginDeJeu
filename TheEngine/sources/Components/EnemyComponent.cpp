#include <random>
#include <vector>
#include "EnemyComponent.h"
#include "SpawnState.h"
#include "WanderState.h"
#include "DeadState.h"
#include "AtlasComponent.h"
#include "AnimationComponent.h"
#include "BulletComponent.h"
#include "TiledComponent.h"


EnemyComponent::EnemyComponent()
{
    m_states["spawn"] = new SpawnState();
    m_states["wander"] = new WanderState();
    m_states["dead"] = new DeadState();
}

EnemyComponent::~EnemyComponent()
{
    for (auto& pair : m_states)
        delete pair.second;
    m_states.clear();

	m_atlas = nullptr;
	m_animation = nullptr;
	m_bullet = nullptr;
	m_map = nullptr;
    m_bullet = nullptr;
}

void EnemyComponent::Start()
{
	m_atlas = m_Entity->GetComponent<AtlasComponent>();

	m_animation = m_Entity->GetComponent<AnimationComponent>();

    homer::Entity* mapEntity = homer::Engine::Get()->world()->Find("Map");
    if (mapEntity != nullptr)
        m_map = mapEntity->GetComponent<TiledComponent>();

	//on regarde en bas et on démarre l'ennemi dans l'état "spawn"
    m_atlas->SetFrame("bas");
    ChangeState("spawn");


}

void EnemyComponent::Update(float dt)
{
    m_shootTimer += dt;

    if (m_currentState != nullptr)
    {
        m_currentState->Execute(this, dt);
    }
}

void EnemyComponent::ChangeState(const std::string& state)
{
    if (m_states.count(state) > 0)
    {
        if (m_currentState)
        {
            m_currentState->OnExit(this);
        }

        m_currentState = m_states[state];
        m_currentState->OnEnter(this);
    }
}

bool EnemyComponent::IsBlockedAheadEnemy(float dt) const
{
    if (m_Entity == nullptr || m_map == nullptr)
        return false;

    float nextX = m_Entity->GetX() + m_dirX * m_speed * dt;
    float nextY = m_Entity->GetY() + m_dirY * m_speed * dt;

    const float w = 32.0f, h = 32.0f;
    return m_map != nullptr && m_map->IsBlocked(nextX, nextY, w, h);
}

bool EnemyComponent::MoveEnemy(float dt)
{
    if (IsBlockedAheadEnemy(dt))
        return false;

    m_Entity->SetPositionX(m_Entity->GetX() + m_dirX * m_speed * dt);
    m_Entity->SetPositionY(m_Entity->GetY() + m_dirY * m_speed * dt);


    return true;
}


void EnemyComponent::ChooseNewDirectionEnemy()
{
    const float w = 32.0f, h = 32.0f;   // taille du char à l'écran
    
    // Gauche, Droite, Haut, Bas
    static const int dirs[4][2] = {
        {-1,  0},
        { 1,  0},
        { 0, -1},
        { 0,  1}
    };

    // Générateur créé une seule fois
    static std::mt19937 rng{ std::random_device{}() };

    // Directions libres : on teste un petit pas dans chacune
    std::vector<int> freeDirs;
    if (m_Entity != nullptr && m_map != nullptr)
    {
        const float step = 2.0f;   // en pixels, assez petit pour détecter un mur collé
        for (int i = 0; i < 4; ++i)
        {
            float x = m_Entity->GetX() + dirs[i][0] * step;
            float y = m_Entity->GetY() + dirs[i][1] * step;
            if (!m_map->IsBlocked(x, y, w, h))
                freeDirs.push_back(i);
        }
    }

    int index;
    if (!freeDirs.empty())
    {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(freeDirs.size()) - 1);
        index = freeDirs[dist(rng)];
    }
    else
    {
        // Complètement coincé : on tire parmi les 4, peu importe
        std::uniform_int_distribution<int> dist(0, 3);
        index = dist(rng);
    }

    m_dirX = static_cast<float>(dirs[index][0]);
    m_dirY = static_cast<float>(dirs[index][1]);

    FaceDirectionEnemy(m_dirX, m_dirY);
}

void EnemyComponent::FaceDirectionEnemy(float dirX, float dirY)
{
    //direction de la balle selon la direction de l'ennemi
    if (dirX < 0.0f)
    {
        m_atlas->SetFrame("gauche");
    } else if (dirX > 0.0f)
    {
        m_atlas->SetFrame("droite");
    } else if (dirY < 0.0f)
    {
        m_atlas->SetFrame("haut");
    } else if (dirY > 0.0f)
    {
        m_atlas->SetFrame("bas");
    }
}

bool EnemyComponent::CanShootEnemy() const
{
    if (m_bullet != nullptr && m_shootTimer >= m_shootCooldown && !m_bullet->IsActive())
    {
        return true;
    }
    return false;
}

void EnemyComponent::ShootEnemy()
{

    if (!CanShootEnemy())
    {
        return;
    }

	//direction de la balle selon la direction de l'ennemi
    if (m_dirX < 0.0f)
    {
        m_bullet->GetComponent<AtlasComponent>()->SetFrame("gauche");
    }
    else if (m_dirX > 0.0f)
    {
        m_bullet->GetComponent<AtlasComponent>()->SetFrame("droite");
    }
    else if (m_dirY < 0.0f)
    {
        m_bullet->GetComponent<AtlasComponent>()->SetFrame("haut");
    }
    else if (m_dirY > 0.0f)
    {
        m_bullet->GetComponent<AtlasComponent>()->SetFrame("bas");
    }

    m_bullet->SetPositionX(m_Entity->GetX() + 12);
    m_bullet->SetPositionY(m_Entity->GetY() + 12);
    m_bullet->GetComponent<BulletComponent>()->Fire(m_dirX, m_dirY, "Player");
    m_bullet->SetActive(true);

    m_shootTimer = 0.0f;
}

void EnemyComponent::SetBullet(homer::Entity* bullet)
{
    m_bullet = bullet;
}

void EnemyComponent::RespawnEnemy(float x, float y)
{
    m_Entity->SetPositionX(x);
    m_Entity->SetPositionY(y);

    m_dirX = 0.0f;
    m_dirY = 1.0f;
    m_shootTimer = 0.0f;
    FaceDirectionEnemy(m_dirX, m_dirY);

    //avant de faire apparaitre l'enemy, je joue une animation d'apparition à la position du point de spawn
    homer::Entity* spawnEffect = homer::Engine::Get()->world()->Find("SpawnEffect");
    if (spawnEffect != nullptr)
    {
        spawnEffect->SetPositionX(m_dirX);
        spawnEffect->SetPositionY(m_dirY);

        AnimationComponent* anim = spawnEffect->GetComponent<AnimationComponent>();
        if (anim != nullptr)
            anim->Play("spawnEffect", false);

        spawnEffect->SetActive(true);
    }

    m_Entity->SetActive(true);//activer enemy
    ChangeState("spawn"); //mettre dans l'etat spawn
}

void EnemyComponent::DieEnemy()
{
	//deja mort ou en train de spawn, on ne fait rien
    if (m_currentState == m_states["dead"] || m_currentState == m_states["spawn"])
        return;

	ChangeState("dead");
}
