#include "Player.h"



Player::Player() {
    mPlayerCollider.radius = 1.f;
    mPlayerCollider.centre = mPlayerPos;
}

void Player::HandleInput(const Input& input) {

    zInput = 0.f;
    if (input.IsDown(Key::W)) zInput += 1.f;
    if (input.IsDown(Key::S)) zInput -= 1.f;

    xInput = 0.f;
    if (input.IsDown(Key::A)) xInput += 1.f;
    if (input.IsDown(Key::D)) xInput -= 1.f;

    if (input.WasPressed(MouseButton::Left)) mShootInput = true;
    else mShootInput = false;

    mYaw -= input.MouseDeltaX() * 0.005f;
    mPitch = std::clamp(mPitch - input.MouseDeltaY() * 0.005f, -1.5f, 1.5f);
    
}

void Player::Update(float deltaTime, const std::vector<Vector>& walls, BulletManager& bulletManager) {

    mPlayerRotation = Motor::Rotation(Angle::FromRadians(mYaw), mUp);

    mLocalForward = (mPlayerRotation * mForward * ~mPlayerRotation).Grade2();
    mLocalRight = (mPlayerRotation * mRight * ~mPlayerRotation).Grade2();


    const Motor shootRotation = Motor::Rotation(Angle::FromRadians(mYaw), mUp) * Motor::Rotation(Angle::FromRadians(-mPitch), mRight);
    const BiVector shootDir = (shootRotation * mForward * ~shootRotation).Grade2();

    if (mShootInput) Shoot(shootDir, bulletManager);


    const bool isMoving = xInput != 0 || zInput != 0;

    const float targetSpeed = isMoving ? mMaxSpeed : 0.0f;

    const float t = 1.f - std::exp(-mAcceleration * deltaTime);

    mSpeed += (targetSpeed - mSpeed) * t;

    if (mSpeed < 0.001f && !isMoving)
        mSpeed = 0.f;


    if (isMoving)
        mDirection = (mLocalForward * zInput + mLocalRight * xInput).Normalized();

    if (mSpeed <= 0.f)
        return;


    const Motor movement = Motor::Translation(mSpeed * deltaTime, !mDirection);
    mPlayerPos = (movement * mPlayerPos * ~movement).Grade3();
    mPlayerCollider.centre = mPlayerPos;
    

    // Handle collisions
    for (const auto& wall : walls) {
        if (const auto collision = DetectCollision(mPlayerCollider, wall); collision.has_value()) {
            const float depth = collision.value().penetration;
            
            Motor transform = TranslationMotor(collision.value().normal * depth);
            mPlayerPos = (transform * mPlayerPos * ~transform).Grade3();
            mPlayerCollider.centre = mPlayerPos;
        }
    }

}


void Player::Shoot(const BiVector direction, BulletManager& bulletManager) {
    
    Motor offset = TranslationMotor(LineDirection(mUp * 3));

    TriVector bulletPos = (offset * mPlayerPos * ~offset).Grade3();

    bulletManager.AddBullet(bulletPos, direction);

}



TriVector Player::GetPosition() const {
    return mPlayerPos;
}

Motor Player::GetRotation() const {
    return mPlayerRotation;
}

BiVector Player::GetForward() const {
    return mLocalForward;
}

BiVector Player::GetRight() const {
    return mLocalRight;
}

BiVector Player::GetUp() const {
    return mLocalUp;
}

SphereCollider& Player::GetCollider() {
    return mPlayerCollider;
}
