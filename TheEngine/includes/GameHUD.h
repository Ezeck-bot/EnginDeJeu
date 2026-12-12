#pragma once
#include "Component.h"
#include "Observer.h"

class TiledComponent;

class EnemyCounterHud : public homer::Component, public homer::Observer<int> {
public:
	EnemyCounterHud(unsigned int iconGid);
	~EnemyCounterHud();

	virtual void Start() override;

	virtual void OnNotify(const int& value) override;

private:
	unsigned int m_iconGid;
	TiledComponent* m_map = nullptr;
};