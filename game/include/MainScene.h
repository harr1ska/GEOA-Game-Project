#pragma once
#include "GameScene.h"
#include "FollowCamera.h"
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

    FollowCamera mCamera;
    uint32_t mSphereID = 0;
    float mTime = 0.f;

    bool mForwardInput = false;
    bool mBackwardInput = false;
    bool mLeftInput = false;
    bool mRightInput = false;

    float mMovementSpeed = 10.f;
    Motor mPlayerTranslation = { 1.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f };
    SphereCollider mPlayerCollider = {};

};

