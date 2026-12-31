#pragma once
#include <vector>
#include "Bullet.h"
#include "PGA.h"



class BulletManager {

public:

	std::vector<uint32_t> Update(float deltaTime, const std::vector<Vector>& walls);
	void AddBullet(TriVector position, BiVector direction);

	std::vector<Bullet>& GetBullets();

private:

	std::vector<Bullet> mBullets = {};

};