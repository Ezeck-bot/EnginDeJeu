#include "Menu.h"
#include "Engine.h"
#include "Entity.h"
#include "TexteComponent.h"
#include "AtlasComponent.h"
#include "AnimationComponent.h"
#include "ControllerComponent.h"
#include "EnemyComponent.h"
#include "BulletComponent.h"
#include "TiledComponent.h"
#include "CollisionComponent.h"
#include "EndOfAnimationComponent.h"
#include "LevelComponent.h"
#include "PlayerComponent.h"


void Menu::Load() {

    // map 
    homer::Entity* map = homer::Engine::Get()->world()->Create("Map");
    TiledComponent* tiled = map->AddComponent<TiledComponent>("Assets/Map/Menu.tmx", 1.27f);
    tiled->SetTileType(1, TileType::Brick);
    tiled->SetTileType(5, TileType::Steel);

    //Le world crée l'entity menu
    homer::Entity* menu = homer::Engine::Get()->world()->Create("Menu");
    //texte scene
    menu->AddComponent<TexteComponent>("Tuer tous les ennemis pour commencer \nAppuyer sur `ESC` pour afficher les aides", 20, 120, 450);
    
    //chargé l'image et affiché la partie qui le concerne pour le player
    homer::Entity* player = homer::Engine::Get()->world()->Create("player");

    AtlasComponent* image_player = player->AddComponent<AtlasComponent>("Assets/Images/Player.png");

    image_player->AddFrame("haut", 0, 0, 26, 32);
    image_player->AddFrame("droite", 32, 0, 26, 32);
    image_player->AddFrame("bas", 64, 0, 26, 32);
    image_player->AddFrame("gauche", 96, 0, 26, 32);
    image_player->SetFrame("haut");

    PlayerComponent* playerComp = player->AddComponent<PlayerComponent>();
	playerComp->SpawnOriginel(330, 550); //position de départ du player

    //activer les controller
    player->AddComponent<ControllerComponent>();

    for (size_t i = 0; i < 10; i++)
    {
        homer::Entity* playerBullet = homer::Engine::Get()->world()->Create("Bullet_Player_" + std::to_string(i));
        AtlasComponent* bullet_player_atlas = playerBullet->AddComponent<AtlasComponent>("Assets/Images/Bullet2.png");
        bullet_player_atlas->AddFrame("haut", 0, 0, 6, 7);
        bullet_player_atlas->AddFrame("droite", 7, 0, 6, 7);
        bullet_player_atlas->AddFrame("bas", 14, 0, 6, 7);
        bullet_player_atlas->AddFrame("gauche", 22, 0, 6, 7);
        bullet_player_atlas->SetFrame("haut");
        playerBullet->AddComponent<BulletComponent>(300.0f, 2.0f);  // vitesse, durée de vie
        playerBullet->SetActive(false);
		player->GetComponent<ControllerComponent>()->RegisterBullet(playerBullet);
    }


    //collision
    player->AddComponent<homer::CollisionComponent>("Player", 32.0f, 32.0f);

    //----ENEMY
    homer::Entity* levelEntity = homer::Engine::Get()->world()->Create("Level");
	LevelComponent* level = levelEntity->AddComponent<LevelComponent>(m_nombreTotalEnemyLevel, m_nombreTotalEnemyVisible, m_spawnInterval); // nombre total d'enemy à tuer, nombre d'enemy à afficher en même temps, temps entre chaque spawn d'enemy

    level->AddSpawnPoint(540.0f, 25.0f);
    level->AddSpawnPoint(20.6f, 25.0f);
    level->AddSpawnPoint(250.6f, 25.0f);

    for (size_t i = 0; i < m_nombreTotalEnemyVisible; i++)
    {
        homer::Entity* enemy = homer::Engine::Get()->world()->Create("Enemy_" + std::to_string(i));
        AtlasComponent* enemy_atlas = enemy->AddComponent<AtlasComponent>("Assets/Images/Enemy.png");

        enemy_atlas->AddFrame("haut", 0, 0, 32, 32);
        enemy_atlas->AddFrame("droite", 32, 0, 32, 32);
        enemy_atlas->AddFrame("bas", 64, 0, 32, 32);
        enemy_atlas->AddFrame("gauche", 96, 0, 32, 32);
        enemy_atlas->SetFrame("bas");

        enemy->AddComponent<homer::CollisionComponent>("Enemy", 32.0f, 32.0f);

        // balle propre à cet ennemi
        homer::Entity* enemyBullet = homer::Engine::Get()->world()->Create("Bullet_Enemy_" + std::to_string(i));
        AtlasComponent* bullet_atlas = enemyBullet->AddComponent<AtlasComponent>("Assets/Images/Bullet2.png");
        bullet_atlas->AddFrame("haut", 0, 0, 6, 7);
        bullet_atlas->AddFrame("droite", 7, 0, 6, 7);
        bullet_atlas->AddFrame("bas", 14, 0, 6, 7);
        bullet_atlas->AddFrame("gauche", 22, 0, 6, 7);
        bullet_atlas->SetFrame("haut");
        enemyBullet->AddComponent<BulletComponent>(200.0f, 4.0f);  // vitesse, durée de vie
        enemyBullet->SetActive(false);

        // l'ennemi reçoit sa balle
        EnemyComponent* enemyComp = enemy->AddComponent<EnemyComponent>();
        enemyComp->SetBullet(enemyBullet);

        enemy->SetActive(false);
        level->RegisterEnemy(enemy);
    }

    //animation
    homer::Entity* explosion = homer::Engine::Get()->world()->Create("Explosion");

    AnimationComponent* anim1 = explosion->AddComponent<AnimationComponent>("Assets/Images/explosion.png");
    anim1->InitAnimation(2, 32, 32);
    anim1->AddClip("explosion", 0, 2, 0.15f);

    explosion->AddComponent<EndOfAnimationComponent>();   // se désactive à la fin de l'animation
    explosion->SetActive(false);

	//effet pour l'etat indestructible
    homer::Entity* indestructible = homer::Engine::Get()->world()->Create("Indestructible");
    AnimationComponent* anim2 = indestructible->AddComponent<AnimationComponent>("Assets/Images/effects.png");
    anim2->InitAnimation(2, 32, 32);
    anim2->AddClip("indestructible", 0, 2, 0.3f);

    indestructible->AddComponent<EndOfAnimationComponent>();   // se désactive à la fin de l'animation
    indestructible->SetActive(false);

    //effet pour l'etat apparution
    homer::Entity* spawnEffect = homer::Engine::Get()->world()->Create("SpawnEffect");
    AnimationComponent* anim3 = spawnEffect->AddComponent<AnimationComponent>("Assets/Images/spawnEffect.png");
    anim3->InitAnimation(2, 30, 30);
    anim3->AddClip("spawnEffect", 0, 2, 0.3f);

    spawnEffect->AddComponent<EndOfAnimationComponent>();   // se désactive à la fin de l'animation
    spawnEffect->SetActive(false);
}