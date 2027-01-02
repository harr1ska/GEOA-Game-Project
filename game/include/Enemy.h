#pragma once
#include "PGA.h"
#include "Collisions.h"
#include "Player.h"



class Enemy {

public:

    Enemy(TriVector startPos);

    void Update(float deltaTime, Player& player, const std::vector<Vector>& walls);

    void TakeDamage();

    bool IsDead() const;

    const SphereCollider& GetCollider() const;
    TriVector GetPosition() const;
    void SetPosition(TriVector newPos);


private:

    TriVector mPosition = {};
    BiVector mDirection = {};

    SphereCollider mCollider = {};

    float mMovementSpeed = 8.f;

    int mHitpoints = 4;

    bool mDead = false;

};