#include "Aide.h"
#include "Engine.h"
#include "Entity.h"
#include "BulletComponent.h"
#include "TexteComponent.h"
#include "ControllerComponent.h"
#include "TiledComponent.h"

void Aide::Load()
{
    homer::Entity* map = homer::Engine::Get()->world()->Create("Map");
    TiledComponent* tiled = map->AddComponent<TiledComponent>("Assets/Map/Aide.tmx", 1.27f);
    tiled->SetTileType(1, TileType::Brick);
    tiled->SetTileType(5, TileType::Steel);

    //afficher le texte
    homer::Entity* aide = homer::Engine::Get()->world()->Create("Aide");

    //Texte
    aide->AddComponent<TexteComponent>("`P` pour aller au niveau suivant \n `Q` pour aller au niveau precedent \n `WASD` pour bouger le player \n `ESPACE` pour tirer \n `K` pour Play la music \n `I` pour jouer un sfx \n `P` pour mettre pause a la musique \n `R` pour continuer la music \n `H` pour stop la music \n `J` Pour diminuer le volume \n `L` pour augmenter le volume", 20, 150, 200);

    //activer les controller
    aide->AddComponent<ControllerComponent>();
}
