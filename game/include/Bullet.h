#pragma once
#include "PGA.h"
#include "Collisions.h"
#include <vector>



class Bullet {

public:

	Bullet(TriVector startPos, BiVector startDir);

	void Update(float deltaTime, const std::vector<Vector>& walls);

	TriVector GetPosition() const;
	bool ToBeDestroyed() const;


private:

	float mBulletSpeed = 50.f;
	int mBounceCount = 0;
	int mMaxBounces = 4;
	bool mToBeDestroyed = false;

	BiVector mDirection{};
	TriVector mPosition{};

	SphereCollider mCollider = {};

};