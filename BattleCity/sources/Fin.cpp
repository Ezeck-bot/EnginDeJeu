#include "Fin.h"
#include "Engine.h"
#include "Entity.h"
#include "BulletComponent.h"
#include "TiledComponent.h"
#include "ControllerComponent.h"

void Fin::Load()
{
    // map 
    homer::Entity* map = homer::Engine::Get()->world()->Create("Map");
    TiledComponent* tiled = map->AddComponent<TiledComponent>("Assets/Map/Fin.tmx", 1.27f);
    tiled->SetTileType(1, TileType::Brick);
    tiled->SetTileType(5, TileType::Steel);

    homer::Entity* fin = homer::Engine::Get()->world()->Create("Fin");

    //activer les controller
    fin->AddComponent<ControllerComponent>();
}
