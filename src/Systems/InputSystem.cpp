#include "InputSystem.hpp"
#include "Velocity.hpp"
#include <SFML/Window/Keyboard.hpp>

void InputSystem::update(float deltaTime) {
    for (auto entity : entities_) {
        auto velocity = componentManager_->getComponent<Velocity>(entity);

        if (velocity) {
            // Reset horizontal velocity
            velocity->velocity.x = 0.0f;

            // Handle input
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
                velocity->velocity.x = -200.0f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
                velocity->velocity.x = 200.0f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
                // Jump logic (handled in MovementSystem with ground check)
                if (std::abs(velocity->velocity.y) < 0.1f) {
                    velocity->velocity.y = -400.0f;
                }
            }
        }
    }
}
