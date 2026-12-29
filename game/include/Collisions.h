#pragma once
#include <optional>
#include "PGA.h"


struct SphereCollider {

	TriVector centre = {};
	float radius = 0.f;

};

struct Collision {

	float penetration = 0.f;
	TriVector normal = {};

};


static std::optional<Collision> DetectCollision(const SphereCollider& sphere, const Vector& wall) {

    const float signedDistance = sphere.centre & wall;

    if (signedDistance >= sphere.radius)
        return std::nullopt;

    Collision collision{};

    collision.penetration = sphere.radius - signedDistance;

    collision.normal = TriVector::Direction(wall.e1(), wall.e2(), wall.e3());

    return collision;

}

// Backup implementation
//void MainScene::OnUpdate(float deltaTime) {
//
//    mTime += deltaTime;
//
//
//    BiVector direction{};
//
//    // Change direction based on input
//    direction.e03() += xInput;
//    direction.e01() += zInput;
//    if (direction.VNorm() != 0)
//        direction /= direction.VNorm();     // Normalise vanishing part
//
//
//    TriVector playerPos = ApplyMotor(mPlayerTranslation, TriVector::Point(0.f, 0.f, 0.f));
//    BiVector localUp = playerPos & ApplyMotor(mPlayerTranslation, TriVector::Point(0.f, 1.f, 0.f));     // Construct a bivector line representing the player's up vector using join
//    mPlayerCollider.centre = (TranslationMotor(LineDirection(localUp * 2.f)) * playerPos * ~TranslationMotor(LineDirection(localUp * 2.f))).Grade3();
//
//    const float speed = mMovementSpeed * deltaTime;
//
//    const Motor rotation = { Motor::Rotation(Angle::FromRadians(mCamera.GetYaw() + std::numbers::pi), localUp) };
//    direction = (rotation * direction * ~rotation).Grade2();
//
//
//    for (const auto& wall : mWalls) {
//        if (auto const collision = DetectCollision(mPlayerCollider, wall); collision.has_value()) {
//            const float depth = collision.value().penetration;
//
//            Motor transform = TranslationMotor(collision.value().normal * depth);
//            mPlayerTranslation = transform * mPlayerTranslation;
//        }
//    }
//
//
//    const Motor translation = { 1.f, direction.e01() * speed * 0.5f, 0.f, direction.e03() * speed * 0.5f, 0.f, 0.f, 0.f, 0.f };
//    mPlayerTranslation = translation * mPlayerTranslation;
//
//    mCamera.Update(deltaTime, playerPos, mWalls);
//    TriVector target = (TranslationMotor(LineDirection(localUp * mCamera.GetFollowHeight())) * playerPos * ~TranslationMotor(LineDirection(localUp * mCamera.GetFollowHeight()))).Grade3();
//    SetCamera(mCamera.GetPosition(), target);
//
//    // Transform mesh
//    if (MeshInstance* mesh = FindInstance("pheasant"))
//        mesh->transform = rotation * mPlayerTranslation;
//
//}

// Working implementation copy
//void MainScene::OnUpdate(float deltaTime) {
//
//    mTime += deltaTime;
//
//
//    //BiVector direction{};
//    //
//    //// Change direction based on input
//    //direction.e03() += xInput;
//    //direction.e01() += zInput;
//    //if (direction.VNorm() != 0)
//    //    direction /= direction.VNorm();     // Normalise vanishing part
//
//
//    //TriVector playerPos = ApplyMotor(mPlayerTranslation, TriVector::Point(0.f, 0.f, 0.f));
//    //BiVector localUp = playerPos & ApplyMotor(mPlayerTranslation, TriVector::Point(0.f, 1.f, 0.f));     // Construct a bivector line representing the player's up vector using join
//    //mPlayerCollider.centre = (TranslationMotor(LineDirection(localUp * 2.f)) * playerPos * ~TranslationMotor(LineDirection(localUp * 2.f))).Grade3();
//
//    //const float speed = mMovementSpeed * deltaTime;
//
//
//    //direction = (rotation * direction * ~rotation).Grade2();
//
//
//    //for (const auto& wall : mWalls) {
//    //    if (auto const collision = DetectCollision(mPlayerCollider, wall); collision.has_value()) {
//    //        const float depth = collision.value().penetration;
//
//    //        Motor transform = TranslationMotor(collision.value().normal * depth);
//    //        mPlayerTranslation = transform * mPlayerTranslation;
//    //    }
//    //}
//
//
//    const TriVector up = { 0.f, 1.f, 0.f, 0.f };
//    const TriVector forward = { 0.f, 0.f, 1.f, 0.f };
//    const TriVector right = { 1.f, 0.f, 0.f, 0.f };
//
//    const BiVector localUp = mPlayerPos & up;
//
//    const Motor rotation = { Motor::Rotation(Angle::FromRadians(mCamera.GetYaw() + std::numbers::pi), localUp) };
//
//    const Vector& ground = mWalls[0];
//    const BiVector view = mCamera.GetPosition() & mPlayerPos;
//    const BiVector localForward = ((view | ground) * ~ground).Grade2();
//
//    //BiVector localForward = mPlayerPos & forward;
//    BiVector localRight = mPlayerPos & right;
//
//    if (mShowAxes) {
//        DrawDebugLine(localUp, 10.f, Scene::Color::Red());
//        DrawDebugLine(localForward, 10.f, Scene::Color::Blue());
//        DrawDebugLine(localRight, 10.f, Scene::Color::Green());
//    }
//
//    if (xInput || zInput) {
//        const BiVector direction = localForward * zInput + localRight * xInput;
//        DrawDebugLine(direction, 10.f);
//        const Motor translation = Motor::Translation(mMovementSpeed * deltaTime, !direction);
//        mPlayerPos = (translation * mPlayerPos * ~translation).Grade3();
//    }
//
//
//
//
//    mCamera.Update(deltaTime, mPlayerPos, mWalls);
//    TriVector target = (TranslationMotor(LineDirection(localUp * mCamera.GetFollowHeight())) * mPlayerPos * ~TranslationMotor(LineDirection(localUp * mCamera.GetFollowHeight()))).Grade3();
//    SetCamera(mCamera.GetPosition(), target);
//
//    // Transform mesh
//    if (MeshInstance* mesh = FindInstance("pheasant"))
//        mesh->transform = rotation * mPlayerTranslation;
//
//}