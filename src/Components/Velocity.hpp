#pragma once

#include "Component.hpp"
#include <SFML/Graphics.hpp>

/**
 * @brief Velocity component for movement
 */
struct Velocity : public Component {
    sf::Vector2f velocity{0.0f, 0.0f};
    float maxSpeed = 300.0f;
};
