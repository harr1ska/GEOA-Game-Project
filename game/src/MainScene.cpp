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

    mEnemyManager.AddEnemy(TriVector(20.f, 0.f, 0.f, 1.f));
    mEnemyManager.AddEnemy(TriVector(0.f, 0.f, 40.f, 1.f));
    mEnemyManager.AddEnemy(TriVector(-60.f, 0.f, 0.f, 1.f));
    mEnemyManager.AddEnemy(TriVector(0.f, 0.f, -80.f, 1.f));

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


    mEnemyManager.Update(deltaTime, mPlayer, mWalls);

    const auto& enemies = mEnemyManager.GetEnemies();

    // Add missing enemy spheres.
    while (mEnemySpheres.size() < enemies.size()) {
        const uint32_t index = mEnemySpheres.size();
        mEnemySpheres.push_back(AddSphere(enemies[index].GetPosition(), enemies[index].GetCollider().radius, Scene::Material::Glossy( Scene::Color(0.8f, 0.2f, 0.2f), 0.1f)));
    }

    // Update enemy sphere positions.
    for (uint32_t i = 0; i < enemies.size(); ++i) {
        auto* sphere = GetSphere(mEnemySpheres[i]);

        if (sphere == nullptr) {
            std::cout << "Invalid sphere handle at enemy index: " << i << '\n';
            continue;
        }

        sphere->center = enemies[i].GetPosition();
    }


    // Check which bullet sphere indices have been marked for deletion
    const auto removedIndices = mBulletManager.Update(deltaTime, mWalls);

    std::vector<uint32_t> sortedIndices = removedIndices;

    std::sort(sortedIndices.begin(), sortedIndices.end(), std::greater<>());

    for (const uint32_t bulletIndex : sortedIndices) {

        if (bulletIndex >= mBulletSpheres.size())
            continue;

        const uint32_t sphereIndex = mBulletSpheres[bulletIndex];

        if (RemoveSphere(sphereIndex)) {

            // Every sphere after this one has shifted down by one.
            for (auto& id : mBulletSpheres) {
                if (id > sphereIndex)
                    --id;
            }

            for (auto& id : mEnemySpheres) {
                if (id > sphereIndex)
                    --id;
            }
        }

        // Remove the bullet's visual handle.
        mBulletSpheres.erase(mBulletSpheres.begin() + bulletIndex);
    }

    // Add missing spheres
    while (mBulletManager.GetBullets().size() > mBulletSpheres.size()) {
        const uint32_t index = mBulletSpheres.size();
        mBulletSpheres.push_back(AddSphere(mBulletManager.GetBullets()[index].GetPosition(), 0.2f, Scene::Material::Glossy(Scene::Color(0.8f, 0.8f, 0.3f), 0.1f)));
    }

    // Update sphere positions
    for (uint32_t i = 0; i < mBulletManager.GetBullets().size(); ++i) {
        auto* sphere = GetSphere(mBulletSpheres[i]);

        if (sphere == nullptr) {
            std::cout << "Invalid sphere handle at bullet index: " << i << '\n';
            continue;
        }

        sphere->center = mBulletManager.GetBullets()[i].GetPosition();
    }


    if (mShowAxes) {
        DrawDebugAxes(mPlayer.GetRotation(), 10.f);
        for (const auto& enemy : mEnemyManager.GetEnemies())
            DrawDebugPoint(enemy.GetPosition(), 0.5f);
        DrawDebugPoint(mPlayer.GetPosition(), 0.5f);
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
