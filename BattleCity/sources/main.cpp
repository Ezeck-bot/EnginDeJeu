
#include "Engine.h"
#include "Menu.h"
#include "Aide.h"
#include "Niveau1.h"
#include "Niveau2.h"
#include "Niveau3.h"
#include "Fin.h"
#ifdef _WIN32

#ifdef _DEBUG
#include "vld.h"
#endif // DEBUG


#define WIN32_LEAN_AND_MEAN
#define VC_EXTRALEAN
#include <windows.h>


static void InitGame()
{
	homer::Engine* eng = homer::Engine::Get();

	//passe les paramètres de la fenetres
	eng->Init("Battle City", 610, 600);

	//enregistrer les scenes
	eng->world()->Register("Menu", new Menu());
	eng->world()->Register("Aide", new Aide());
	eng->world()->Register("Niveau1", new Niveau1());
	eng->world()->Register("Niveau2", new Niveau2());
	eng->world()->Register("Niveau3", new Niveau3());
	eng->world()->Register("Fin", new Fin());

	//chager l'ordre des scenes
	eng->world()->InitSceneOrder();

	// Charger la scène de départ
	eng->world()->Load("Menu");
}


INT WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ PSTR, _In_ INT) {
#else

int main(int argc, char** argv) {
#endif

	InitGame();

	homer::Engine* eng = homer::Engine::Get();
	//lance le jeu
	eng->Start();

	delete eng;
	return 0;
}