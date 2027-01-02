#pragma once
#include <vector>
#include <algorithm>
#include "Input.h"
#include "PGA.h"
#include "Collisions.h"
#include "BulletManager.h"



class Player {

public:

	Player();

	void HandleInput(const Input& input);
	void Update(float deltaTime, const std::vector<Vector>& walls, BulletManager& bulletManager);

    void Shoot(const BiVector direction, BulletManager& bulletManager);

    TriVector GetPosition() const;
    Motor GetRotation() const;
    BiVector GetForward() const;
    BiVector GetRight() const;
    BiVector GetUp() const;

    SphereCollider& GetCollider();


private:

    float xInput = 0.f;
    float zInput = 0.f;
    bool mShootInput = false;

    float mYaw = 0.f;
    float mPitch = 0.f;

    float mMaxSpeed = 30.f;
    float mSpeed = 0.f;
    float mAcceleration = 5.f;

    TriVector mPlayerPos = { 0.f, 0.f, 0.f, 1.f };
    BiVector mDirection = { 0.f, 0.f, 0.f, 0.f, 0.f, -1.f };
    Motor mPlayerRotation = {};

    BiVector mForward = { 0.f, 0.f, 0.f, 0.f, 0.f, -1.f };
    BiVector mRight = { 0.f, 0.f, 0.f, -1.f, 0.f, 0.f };
    BiVector mUp = { 0.f, 0.f, 0.f, 0.f, 1.f, 0.f };

    BiVector mLocalForward = mForward;
    BiVector mLocalRight = mRight;
    BiVector mLocalUp = mUp;

    SphereCollider mPlayerCollider = {};

    uint32_t mMeshId = 0;

};