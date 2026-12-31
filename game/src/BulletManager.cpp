#include "BulletManager.h"



std::vector<uint32_t> BulletManager::Update(float deltaTime, const std::vector<Vector>& walls) {

    std::vector<uint32_t> removedIndices;

    for (uint32_t i = 0; i < mBullets.size(); ++i)
        mBullets[i].Update(deltaTime, walls);

    for (uint32_t i = mBullets.size(); i-- > 0;) {
        if (mBullets[i].ToBeDestroyed()) {
            removedIndices.push_back(i);
            mBullets.erase(mBullets.begin() + i);
        }
    }

    return removedIndices;

}

void BulletManager::AddBullet(TriVector position, BiVector direction) {
	mBullets.push_back(Bullet(position, direction));
}

std::vector<Bullet>& BulletManager::GetBullets() {
	return mBullets;
}