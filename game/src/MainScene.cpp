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
    const uint32_t pheasantId = AddMeshInstance(meshId, mPlayer.GetPosition(), "pheasant");

    GetInstance(pheasantId)->scale = 0.25f;

    AddPointLight(TriVector::Point(5.0f, 10.0f, 5.0f), Scene::Color::White(), 1.5f, 50.0f);

}



void MainScene::OnInput(const Input& input) {

    if (input.WasPressed(Key::R))
        mTime = 0.0f;

    mPlayer.HandleInput(input);

    mCamera.HandleInput(input);

}



void MainScene::OnUpdate(float deltaTime) {

    mTime += deltaTime;

    const BiVector up = { 0.f, 0.f, 0.f, 0.f, 1.f, 0.f };

    mPlayer.Update(deltaTime, mWalls, mBulletManager);

    // Transform mesh
    if (MeshInstance* mesh = FindInstance("pheasant"))
        mesh->transform = TranslationMotor(mPlayer.GetPosition()) * mPlayer.GetRotation() * Motor::Rotation(Angle::FromDegrees(180.f), up);

    
    mCamera.Update(deltaTime, mPlayer.GetPosition(), mWalls);

    Motor heightOffset = TranslationMotor(LineDirection(up * mCamera.GetFollowHeight()));
    TriVector target = (heightOffset * mPlayer.GetPosition() * ~heightOffset).Grade3();

    SetCamera(mCamera.GetPosition(), target);

    // Check which sphere indices have been marked for deletion
    const auto removedIndices = mBulletManager.Update(deltaTime, mWalls);

    for (const uint32_t i : removedIndices) {
        mSpheres.erase(mSpheres.begin() + i);
        RemoveSphere(i);
    }

    // Add missing spheres
    while (mBulletManager.GetBullets().size() > mSpheres.size()) {
        const uint32_t index = mSpheres.size();
        mSpheres.push_back(AddSphere(mBulletManager.GetBullets()[index].GetPosition(), 0.1f, Scene::Material::Glossy(Scene::Color(0.8f, 0.8f, 0.3f), 0.1f)));
    }

    // Update sphere positions
    for (uint32_t i = 0; i < mBulletManager.GetBullets().size(); ++i) {
        auto* sphere = GetSphere(i);
        sphere->center = mBulletManager.GetBullets()[i].GetPosition();
    }


    if (mShowAxes) {
        DrawDebugAxes(mPlayer.GetRotation(), 10.f);
    }

}



void MainScene::OnGui() {

    ImGui::Begin("My Scene");
    ImGui::Text("FPS: %.1f", GetFPS());

    ImGui::Separator();
    ImGui::Text("Debug Visualization");
    ImGui::Checkbox("Show Axes", &mShowAxes);
    //ImGui::Checkbox("Show BiVector Lines", &m_showLines);

    ImGui::End();

}
