#pragma once

#include <SFML/Graphics.hpp>
#include "System.hpp"
#include "ComponentManager.hpp"

/**
 * @brief System for collision detection (AABB)
 */
class CollisionSystem : public System {
public:
    void setComponentManager(std::shared_ptr<ComponentManager> cm) {
        componentManager_ = cm;
    }

    void update(float deltaTime) override;

private:
    std::shared_ptr<ComponentManager> componentManager_;
    bool checkAABB(const sf::FloatRect& a, const sf::FloatRect& b);
};
