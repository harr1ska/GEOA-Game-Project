#include "FollowCamera.h"
#include <iostream>



FollowCamera::FollowCamera() {
    mCollider.radius = 1.f;
}



void FollowCamera::HandleInput(const Input& input) {

    mYaw -= input.MouseDeltaX() * mSensitivity;
    mPitch = std::clamp(mPitch - input.MouseDeltaY() * mSensitivity, -1.5f, 1.5f);
    
    mFollowDistance = std::clamp(mFollowDistance - 2.0f * input.ScrollDelta(), 1.f, 50.f);
    //mFollowHeight = std::clamp(mFollowHeight - 2.0f * input.ScrollDelta(), 1.f, 50.f);

}



void FollowCamera::Update(float deltaTime, TriVector targetPos, const std::vector<Vector>& walls) {

    mRotation = Motor::Rotation(Angle::FromRadians(mYaw), mUp) * Motor::Rotation(Angle::FromRadians(mPitch), mRight);   // Combine the 2 rotors for camera rotation

    mDirection = (mRotation * mForward * ~mRotation).Grade2();      // Rotate the camera's current direction based on the world forward BiVector

    BiVector offsetDir = -mDirection * mFollowDistance + mUp * mFollowHeight;       // Calculate the direction in which the camera position should be

    Motor offset = TranslationMotor(LineDirection(offsetDir));      // Construct a motor based on that direction

    mPosition = (offset * targetPos * ~offset).Grade3();        // Translate the camera's position using said offset
    mCollider.centre = mPosition;                               // Recentre the camera's collider


    // Handle collisions
    for (const auto& wall : walls) {
        if (auto const collision = DetectCollision(mCollider, wall); collision.has_value()) {
            const float depth = collision.value().penetration;

            Motor transform = TranslationMotor(collision.value().normal * depth);
            mPosition = (transform * mPosition * ~transform).Grade3();
            mCollider.centre = mPosition;
        }
    }

}



TriVector FollowCamera::GetPosition() const {
    return mPosition;
}

BiVector FollowCamera::GetDirection() const {
    return mDirection;
}

float FollowCamera::GetYaw() const {
    return mYaw;
}

float FollowCamera::GetFollowHeight() const {
    return mFollowHeight;
}

Motor FollowCamera::GetRotation() const {
    return mRotation;
}
