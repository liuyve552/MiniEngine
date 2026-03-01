#pragma once

#include "Component.hpp"
#include <SFML/Graphics.hpp>

/**
 * @brief Collider component for collision detection (AABB)
 */
struct Collider : public Component {
    sf::Vector2f size{32.0f, 32.0f};
    sf::Vector2f offset{0.0f, 0.0f};
    bool isTrigger = false;
    bool isStatic = false;

    sf::FloatRect getBounds(const sf::Vector2f& position) const {
        return sf::FloatRect(
            position.x + offset.x,
            position.y + offset.y,
            size.x,
            size.y
        );
    }
};
