#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "ECS/EntityManager.hpp"
#include "ECS/ComponentManager.hpp"
#include "ECS/SystemManager.hpp"

/**
 * @brief Scene class for managing game scenes
 */
class Scene {
public:
    Scene();
    virtual ~Scene() = default;

    /**
     * @brief Initialize the scene
     */
    virtual void initialize();

    /**
     * @brief Handle events
     */
    virtual void handleEvent(const sf::Event& event);

    /**
     * @brief Update scene logic
     */
    virtual void update(float deltaTime);

    /**
     * @brief Render the scene
     */
    virtual void render(sf::RenderWindow& window);

protected:
    std::shared_ptr<EntityManager> entityManager_;
    std::shared_ptr<ComponentManager> componentManager_;
    std::shared_ptr<SystemManager> systemManager_;
};
