#pragma once
#include "GameScene.h"
#include "Player.h"
#include "FollowCamera.h"
#include "BulletManager.h"
#include <functional>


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
    std::vector<uint32_t> mSpheres = {};

    uint32_t mSphereID = 0;
    float mTime = 0.f;

    // Debug visualisation flags
    bool mShowAxes = true;

};

