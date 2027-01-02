#include "EnemyManager.h"



void EnemyManager::Update(float deltaTime, Player& player, const std::vector<Vector>& walls) {

    for (auto& enemy : mEnemies)
        enemy.Update(deltaTime, player, walls);


    // Resolve enemy-enemy collisions
    for (int i = 0; i < mEnemies.size(); ++i) {

        for (int j = i + 1; j < mEnemies.size(); ++j) {

            if (const auto collision = DetectCollision(mEnemies[i].GetCollider(), mEnemies[j].GetCollider()); collision.has_value()) {
                    
                const TriVector& oldNormal = collision->normal;
                const BiVector normal = { 0.f, 0.f, 0.f, oldNormal.e032(), oldNormal.e013(), oldNormal.e021() };

                const float correction = collision->penetration * 0.5f;

                const Motor movementA = Motor::Translation(correction, !normal);
                const Motor movementB = Motor::Translation(correction, !-normal);
                const TriVector newPosA = (movementA * mEnemies[i].GetPosition() * ~movementA).Grade3();
                const TriVector newPosB = (movementB * mEnemies[j].GetPosition() * ~movementB).Grade3();

                mEnemies[i].SetPosition(newPosA);
                mEnemies[j].SetPosition(newPosB);

            }
        }
    }

}

void EnemyManager::AddEnemy(TriVector position) {

    mEnemies.push_back(Enemy(position));

}

std::vector<Enemy>& EnemyManager::GetEnemies() {
    return mEnemies;
}
