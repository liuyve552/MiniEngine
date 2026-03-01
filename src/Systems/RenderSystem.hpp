#pragma once

#include "System.hpp"
#include "ComponentManager.hpp"
#include <SFML/Graphics.hpp>

/**
 * @brief System for rendering sprites
 */
class RenderSystem : public System {
public:
    void setComponentManager(std::shared_ptr<ComponentManager> cm) {
        componentManager_ = cm;
    }

    void update(float deltaTime) override;
    void render(sf::RenderWindow& window);

private:
    std::shared_ptr<ComponentManager> componentManager_;
};
