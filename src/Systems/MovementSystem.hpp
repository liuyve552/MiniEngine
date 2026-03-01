#pragma once

#include "System.hpp"
#include "ComponentManager.hpp"

/**
 * @brief System for applying velocity to transform
 */
class MovementSystem : public System {
public:
    void setComponentManager(std::shared_ptr<ComponentManager> cm) {
        componentManager_ = cm;
    }

    void update(float deltaTime) override;

private:
    std::shared_ptr<ComponentManager> componentManager_;
    const float gravity_ = 980.0f;  // Pixels per second squared
};
