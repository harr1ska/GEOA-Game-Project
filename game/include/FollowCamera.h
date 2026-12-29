#pragma once
#include <algorithm>
#include <vector>
#include "Input.h"
#include "PGA.h"
#include "Collisions.h"


class FollowCamera {

public:

	FollowCamera();

	void HandleInput(const Input& input);
	void Update(float deltaTime, TriVector targetPos, const std::vector<Vector>& walls);

	TriVector GetPosition() const;
	BiVector GetDirection() const;

	float GetYaw() const;
	float GetFollowHeight() const;
	
	Motor GetRotation() const;


private:

	float mYaw = 0.f;
	float mPitch = 0.f;
	float mFollowDistance = 10.f;
	float mFollowHeight = 5.f;
	float mSensitivity = 0.005f;

	TriVector mPosition = {};
	BiVector mDirection = {};
	Motor mRotation = {};

	BiVector mForward = { 0.f, 0.f, 0.f, 0.f, 0.f, -1.f };
	BiVector mUp = { 0.f, 0.f, 0.f, 0.f, 1.f, 0.f };
	BiVector mRight = { 0.f, 0.f, 0.f, 1.f, 0.f, 0.f };

	SphereCollider mCollider = {};

};