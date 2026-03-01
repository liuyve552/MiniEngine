#include "CollisionSystem.hpp"
#include "Transform.hpp"
#include "Collider.hpp"
#include "Velocity.hpp"

void CollisionSystem::update(float deltaTime) {
    std::vector<EntityID> entityList(entities_.begin(), entities_.end());

    for (size_t i = 0; i < entityList.size(); ++i) {
        auto entity1 = entityList[i];
        auto transform1 = componentManager_->getComponent<Transform>(entity1);
        auto collider1 = componentManager_->getComponent<Collider>(entity1);
        auto velocity1 = componentManager_->getComponent<Velocity>(entity1);

        if (!transform1 || !collider1) continue;

        for (size_t j = i + 1; j < entityList.size(); ++j) {
            auto entity2 = entityList[j];
            auto transform2 = componentManager_->getComponent<Transform>(entity2);
            auto collider2 = componentManager_->getComponent<Collider>(entity2);

            if (!transform2 || !collider2) continue;

            auto bounds1 = collider1->getBounds(transform1->position);
            auto bounds2 = collider2->getBounds(transform2->position);

            if (checkAABB(bounds1, bounds2)) {
                // Simple collision response: stop vertical movement if hitting from above
                if (velocity1 && collider2->isStatic) {
                    if (velocity1->velocity.y > 0) {
                        // Landing on platform
                        transform1->position.y = bounds2.top - collider1->size.y - collider1->offset.y;
                        velocity1->velocity.y = 0;
                    }
                }
            }
        }
    }
}

bool CollisionSystem::checkAABB(const sf::FloatRect& a, const sf::FloatRect& b) {
    return a.left < b.left + b.width &&
           a.left + a.width > b.left &&
           a.top < b.top + b.height &&
           a.top + a.height > b.top;
}
