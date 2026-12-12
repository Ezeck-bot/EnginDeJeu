#include "GameHUD.h"
#include "TiledComponent.h"

EnemyCounterHud::EnemyCounterHud(unsigned int iconGid) : m_iconGid(iconGid) {
}

EnemyCounterHud::~EnemyCounterHud()
{
	m_map = nullptr;
}

void EnemyCounterHud::Start()
{
	m_map = m_Entity->GetComponent<TiledComponent>();
}

//le notify de'l'observer est appelé par le LevelComponent quand le nombre d'ennemis restants change
void EnemyCounterHud::OnNotify(const int& value)
{
	if (m_map == nullptr) return;

	// on ajuste jusqu'à avoir autant d'icônes que d'ennemis restants
	while (m_map->CountTile(m_iconGid) > value)
	{
		if (!m_map->RemoveLastTile(m_iconGid)) break; //remove la derniere icône de l'ennemi
	}
}
