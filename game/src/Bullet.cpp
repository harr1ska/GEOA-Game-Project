#include "Bullet.h"



Bullet::Bullet(TriVector startPos, BiVector startDir) {
	mPosition = startPos;
	mDirection = startDir;
	mCollider.radius = 0.2f;

    mVelocity = mDirection * mBulletSpeed;
}



void Bullet::Update(float deltaTime, const std::vector<Vector>& walls) {

    mVelocity += mGravity * deltaTime;

    // Calculate displacement
    const float speed = std::sqrt(mVelocity[3] * mVelocity[3] + mVelocity[4] * mVelocity[4] + mVelocity[5] * mVelocity[5]);

    const Motor movement = Motor::Translation(speed * deltaTime, !mVelocity);

    mPosition = (movement * mPosition * ~movement).Grade3();
    mCollider.centre = mPosition;

    // Handle collisions
    for (const auto& wall : walls) {
        if (const auto collision = DetectCollision(mCollider, wall); collision.has_value()) {

            if (mBounceCount >= mMaxBounces)
                mToBeDestroyed = true;

            TriVector oldNormal = collision.value().normal;
            BiVector normal = { 0.f, 0.f, 0.f, oldNormal.e032(), oldNormal.e013(), oldNormal.e021() };

            if ((mVelocity | oldNormal).e0() < 0.f) {                   // When dot product is negative, bullet is travelling towards wall, when positive, away.
                mVelocity = (normal * mVelocity * normal).Grade2();     // This discards any possible collisions that might be travelling away from the walls.
                mVelocity /= 1.05f;                                     // Divide to lose speed per bounce

                mBounceCount++;
            }

        }
    }

}



TriVector Bullet::GetPosition() const {
	return mPosition;
}

bool Bullet::ToBeDestroyed() const {
	return mToBeDestroyed;
}