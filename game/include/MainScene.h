#pragma once
#include "GameScene.h"
#include "Player.h"
#include "FollowCamera.h"
#include "BulletManager.h"
#include "EnemyManager.h"
#include "Enemy.h"
#include <functional>
#include <iostream>



class MainScene final : public GameScene {
public:
    explicit MainScene(const std::string& resourceDir) : GameScene(resourceDir) {}

protected:

    void OnInit() override;
    void OnInput(const Input& input) override;
    void OnUpdate(float deltaTime) override;
    void OnGui() override;


private:

    std::vector<Vector> mWalls = {};

    Player mPlayer;
    FollowCamera mCamera;

    BulletManager mBulletManager = {};

    EnemyManager mEnemyManager = {};

    std::vector<uint32_t> mBulletSpheres = {};
    std::vector<uint32_t> mEnemySpheres = {};

    uint32_t mSphereID = 0;
    float mTime = 0.f;

    // Debug visualisation flags
    bool mShowAxes = true;

};

