#pragma once

#include "Component.hpp"
#include <SFML/Graphics.hpp>

/**
 * @brief Transform component for position, rotation, and scale
 */
struct Transform : public Component {
    sf::Vector2f position{0.0f, 0.0f};
    float rotation = 0.0f;
    sf::Vector2f scale{1.0f, 1.0f};
};
