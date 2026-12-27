#include "FollowCamera.h"



FollowCamera::FollowCamera() {

}



void FollowCamera::HandleInput(const Input& input) {

    mYaw += input.MouseDeltaX() * mSensitivity;
    mPitch = std::clamp(mPitch + input.MouseDeltaY() * mSensitivity, -1.4f, 1.4f);

    mFollowDistance = std::clamp(mFollowDistance - 2.0f * input.ScrollDelta(), 1.f, 50.f);

}



void FollowCamera::Update(float deltaTime, TriVector targetPos) {

    BiVector offsetDir = -mForward * mFollowDistance + mUp * mFollowHeight;

    Motor offset = TranslationMotor(LineDirection(offsetDir));

    mPosition = (offset * targetPos * ~offset).Grade3();

}



TriVector FollowCamera::GetPosition() const {
    return mPosition;
}

float FollowCamera::GetYaw() const {
    return mYaw;
}

BiVector FollowCamera::GetForward() const {
    return mForward;
}