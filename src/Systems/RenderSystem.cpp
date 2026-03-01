#include "RenderSystem.hpp"
#include "Transform.hpp"
#include "Sprite.hpp"

void RenderSystem::update(float deltaTime) {
    // Rendering happens in render() method
}

void RenderSystem::render(sf::RenderWindow& window) {
    for (auto entity : entities_) {
        auto transform = componentManager_->getComponent<Transform>(entity);
        auto sprite = componentManager_->getComponent<Sprite>(entity);

        if (transform && sprite && sprite->visible) {
            sprite->sprite.setPosition(transform->position);
            sprite->sprite.setRotation(transform->rotation);
            sprite->sprite.setScale(transform->scale);
            window.draw(sprite->sprite);
        }
    }
}
