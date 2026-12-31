#include "Bullet.h"



Bullet::Bullet(TriVector startPos, BiVector startDir) {
	mPosition = startPos;
	mDirection = startDir;
	mCollider.radius = 0.1f;
}



void Bullet::Update(float deltaTime, const std::vector<Vector>& walls) {

	const Motor movement = Motor::Translation(mBulletSpeed * deltaTime, !mDirection);
	mPosition = (movement * mPosition * ~movement).Grade3();
	mCollider.centre = mPosition;


	for (const auto& wall : walls) {
		if (const auto collision = DetectCollision(mCollider, wall); collision.has_value()) {

			if (mBounceCount >= mMaxBounces)
				mToBeDestroyed = true;

			TriVector oldNormal = collision.value().normal;
			BiVector normal = { 0.f, 0.f, 0.f, oldNormal.e032(), oldNormal.e013(), oldNormal.e021() };
			
			mDirection = mDirection + 2 * (mDirection | normal) * normal;
			mBounceCount++;
		}
	}

}



TriVector Bullet::GetPosition() const {
	return mPosition;
}

bool Bullet::ToBeDestroyed() const {
	return mToBeDestroyed;
}