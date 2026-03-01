#include "MovementSystem.hpp"
#include "Transform.hpp"
#include "Velocity.hpp"

void MovementSystem::update(float deltaTime) {
    for (auto entity : entities_) {
        auto transform = componentManager_->getComponent<Transform>(entity);
        auto velocity = componentManager_->getComponent<Velocity>(entity);

        if (transform && velocity) {
            // Apply gravity
            velocity->velocity.y += gravity_ * deltaTime;

            // Clamp velocity
            if (velocity->velocity.y > velocity->maxSpeed) {
                velocity->velocity.y = velocity->maxSpeed;
            }

            // Update position
            transform->position += velocity->velocity * deltaTime;
        }
    }
}
