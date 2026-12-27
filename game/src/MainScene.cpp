#include "MainScene.h"
#include <cmath>
#include <imgui.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include <algorithm>



void MainScene::OnInit() {

    AddPlane(Vector(0.0f, 0.0f, 1.0f, 0.0f), Scene::Material::Lambert(Scene::Color(0.5f, 0.5f, 0.5f)));     // Floor
    AddPlane(Vector(100.f, 0.0f, -1.0f, 0.0f), Scene::Material::Lambert(Scene::Color(0.5f, 0.5f, 0.5f)));     // Roof
    AddPlane(Vector(100.f, 1.0f, 0.0f, 0.0f), Scene::Material::Lambert(Scene::Color(0.5f, 0.5f, 0.5f)));    // Left wall
    AddPlane(Vector(100.f, -1.0f, 0.0f, 0.0f), Scene::Material::Lambert(Scene::Color(0.5f, 0.5f, 0.5f)));   // Right wall
    AddPlane(Vector(100.f, 0.0f, 0.0f, 1.0f), Scene::Material::Lambert(Scene::Color(0.5f, 0.5f, 0.5f)));    // Front wall
    AddPlane(Vector(100.f, 0.0f, 0.0f, -1.0f), Scene::Material::Lambert(Scene::Color(0.5f, 0.5f, 0.5f)));   // Back wall

    mWalls = {
        Vector(0.0f, 0.0f, 1.0f, 0.0f),
        Vector(100.f, 0.0f, -1.0f, 0.0f),
        Vector(100.f, 1.0f, 0.0f, 0.0f),
        Vector(100.f, -1.0f, 0.0f, 0.0f),
        Vector(100.f, 0.0f, 0.0f, 1.0f),
        Vector(100.f, 0.0f, 0.0f, -1.0f)
    };

    const uint32_t meshId = LoadMesh("pheasant.obj", "pheasant.png");
    const uint32_t pheasantId = AddMeshInstance(meshId, TriVector::Point(0.0f, 0.0f, 0.0f), "pheasant");
    GetInstance(pheasantId)->scale = 0.25f;
    mPlayerCollider.radius = 2.f;

    AddPointLight(TriVector::Point(5.0f, 10.0f, 5.0f), Scene::Color::White(), 1.5f, 50.0f);

}



void MainScene::OnInput(const Input& input) {

    if (input.WasPressed(Key::R))
        mTime = 0.0f;

    mForwardInput = input.IsDown(Key::W);
    mBackwardInput = input.IsDown(Key::S);
    mLeftInput = input.IsDown(Key::A);
    mRightInput = input.IsDown(Key::D);

    mCamera.HandleInput(input);

}



void MainScene::OnUpdate(float deltaTime) {

    mTime += deltaTime;


    BiVector direction{};
    
    // Change direction based on input
    if (mForwardInput)
        direction.e03() -= 1;
    if (mBackwardInput)
        direction.e03() += 1;
    if (mRightInput)
        direction.e01() += 1;
    if (mLeftInput)
        direction.e01() -= 1;
    if (direction.VNorm() != 0)
        direction /= direction.VNorm();     // Normalise vanishing part

   
    TriVector playerPos = ApplyMotor(mPlayerTranslation, TriVector::Point(0.f, 0.f, 0.f));
    BiVector localUp = playerPos & ApplyMotor(mPlayerTranslation, TriVector::Point(0.f, 1.f, 0.f));     // Construct a bivector line representing the player's up vector using join
    mPlayerCollider.centre = ApplyMotor(TranslationMotor(LineDirection(localUp * 2.f)), playerPos);

    const float speed = mMovementSpeed * deltaTime;

    const Motor rotation = { Motor::Rotation(Angle::FromRadians(mCamera.GetYaw() + std::numbers::pi), localUp) };
    direction = (rotation * direction * ~rotation).Grade2();


    for (const auto& wall : mWalls) {
        if (auto const collision = DetectCollision(mPlayerCollider, wall); collision.has_value()) {
            const float depth = collision.value().penetration;

            Motor transform = TranslationMotor(collision.value().normal * depth);
            mPlayerTranslation = transform * mPlayerTranslation;
        }
    }


    const Motor translation = { 1.f, direction.e01() * speed * 0.5f, 0.f, direction.e03() * speed * 0.5f, 0.f, 0.f, 0.f, 0.f };
    mPlayerTranslation = translation * mPlayerTranslation;

    mCamera.Update(deltaTime, playerPos, mWalls);
    SetCamera(mCamera.GetPosition(), ApplyMotor(TranslationMotor(LineDirection(localUp * mCamera.GetFollowHeight())), playerPos));

    // Transform mesh
    if (MeshInstance* mesh = FindInstance("pheasant"))
        mesh->transform = rotation * mPlayerTranslation;

}



void MainScene::OnGui() {

    ImGui::Begin("My Scene");
    ImGui::Text("FPS: %.1f", GetFPS());
    ImGui::End();

}
