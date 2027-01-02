#pragma once
#include "PGA.h"
#include "Enemy.h"
#include "Collisions.h"
#include <vector>


class EnemyManager {

public:

	void Update(float deltaTime, Player& player, const std::vector<Vector>& walls);
	void AddEnemy(TriVector position);

	std::vector<Enemy>& GetEnemies();

private:

	std::vector<Enemy> mEnemies = {};

};
