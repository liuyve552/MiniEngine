#pragma once

#include "Component.hpp"
#include <SFML/Graphics.hpp>
#include <string>

/**
 * @brief Sprite component for rendering
 */
struct Sprite : public Component {
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Color color = sf::Color::White;
    bool visible = true;

    bool loadTexture(const std::string& filename) {
        if (texture.loadFromFile(filename)) {
            sprite.setTexture(texture);
            return true;
        }
        return false;
    }

    void setColor(const sf::Color& col) {
        color = col;
        sprite.setColor(col);
    }
};
