#include "Player.h"



Player::Player() {
    mPlayerCollider.radius = 0.2f;
}

void Player::HandleInput(const Input& input) {

    zInput = 0.f;
    if (input.IsDown(Key::W)) zInput += 1.f;
    if (input.IsDown(Key::S)) zInput -= 1.f;

    xInput = 0.f;
    if (input.IsDown(Key::A)) xInput += 1.f;
    if (input.IsDown(Key::D)) xInput -= 1.f;

    mYaw -= input.MouseDeltaX() * 0.005f;

}

void Player::Update(float deltaTime, const std::vector<Vector>& walls) {

    mPlayerRotation = Motor::Rotation(Angle::FromRadians(mYaw), mUp);
    mLocalForward = (mPlayerRotation * mForward * ~mPlayerRotation).Grade2();
    mLocalRight = (mPlayerRotation * mRight * ~mPlayerRotation).Grade2();
    //mLocalUp = (mPlayerRotation * mUp * ~mPlayerRotation).Grade2();

    const bool isMoving = xInput != 0 || zInput != 0;

    const float targetSpeed = isMoving ? mMovementSpeed : 0.0f;

    const float t = 1.f - std::exp(-mAcceleration * deltaTime);

    mCurrentSpeed += (targetSpeed - mCurrentSpeed) * t;

    if (mCurrentSpeed < 0.001f && !isMoving)
        mCurrentSpeed = 0.f;

    if (mCurrentSpeed <= 0.f)
        return;

    if (isMoving)
        mDirection = (mLocalForward * zInput + mLocalRight * xInput).Normalized();

    const Motor movement = Motor::Translation(mCurrentSpeed * deltaTime, !mDirection);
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

