#pragma once

#include "System.hpp"
#include "ComponentManager.hpp"
#include <SFML/Window.hpp>

/**
 * @brief System for handling input
 */
class InputSystem : public System {
public:
    void setComponentManager(std::shared_ptr<ComponentManager> cm) {
        componentManager_ = cm;
    }

    void update(float deltaTime) override;

private:
    std::shared_ptr<ComponentManager> componentManager_;
};
