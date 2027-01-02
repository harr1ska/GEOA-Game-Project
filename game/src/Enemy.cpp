#include "Enemy.h"



Enemy::Enemy(TriVector startPos) {
    mPosition = startPos;
    mDirection = { 0.f, 0.f, 0.f, 0.f, 0.f, 0.f };

    mCollider.centre = mPosition;
    mCollider.radius = 1.f;
}



void Enemy::Update(float deltaTime, Player& player, const std::vector<Vector>& walls) {

    if (mDead)
        return;

    mDirection = (mPosition & player.GetPosition());

    const Motor movement = Motor::Translation(mMovementSpeed * deltaTime, !mDirection);
    mPosition = (movement * mPosition * ~movement).Grade3();
    mCollider.centre = mPosition;


    if (const auto collision = DetectCollision(mCollider, player.GetCollider()); collision.has_value()) {

        TriVector oldNormal = collision.value().normal;
        BiVector normal = { 0.f, 0.f, 0.f, oldNormal.e032(), oldNormal.e013(), oldNormal.e021() };

        // Move the enemy away from the player.
        const Motor correction = Motor::Translation(collision.value().penetration, !normal);

        mPosition = (correction * mPosition * ~correction).Grade3();
        mCollider.centre = mPosition;

    }

}



void Enemy::TakeDamage() {

    if (mHitpoints > 0)
        mHitpoints -= 1;

}



bool Enemy::IsDead() const {
	return mDead;
}

const SphereCollider& Enemy::GetCollider() const {
	return mCollider;
}

TriVector Enemy::GetPosition() const {
	return mPosition;
}

void Enemy::SetPosition(TriVector newPos) {
    mPosition = newPos;
    mCollider.centre = mPosition;
}
