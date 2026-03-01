#include "Engine.hpp"
#include "Scene.hpp"
#include "Components/Transform.hpp"
#include "Components/Sprite.hpp"
#include "Components/Velocity.hpp"
#include "Components/Collider.hpp"
#include "Systems/RenderSystem.hpp"
#include "Systems/InputSystem.hpp"
#include "Systems/MovementSystem.hpp"
#include "Systems/CollisionSystem.hpp"
#include <iostream>

/**
 * @brief Demo scene with player and platforms
 */
class DemoScene : public Scene {
public:
    void initialize() override {
        Scene::initialize();

        // Create player entity
        EntityID player = entityManager_->createEntity();

        Transform playerTransform;
        playerTransform.position = sf::Vector2f(400.0f, 300.0f);
        playerTransform.scale = sf::Vector2f(1.0f, 1.0f);
        componentManager_->addComponent(player, playerTransform);

        Sprite playerSprite;
        if (!playerSprite.loadTexture("assets/player.png")) {
            std::cerr << "Warning: Could not load player.png, using colored rectangle" << std::endl;
            // Create a simple colored rectangle as fallback
            sf::RenderTexture renderTexture;
            renderTexture.create(32, 32);
            renderTexture.clear(sf::Color::Green);
            renderTexture.display();
            playerSprite.texture = renderTexture.getTexture();
            playerSprite.sprite.setTexture(playerSprite.texture);
        }
        componentManager_->addComponent(player, playerSprite);

        Velocity playerVelocity;
        componentManager_->addComponent(player, playerVelocity);

        Collider playerCollider;
        playerCollider.size = sf::Vector2f(32.0f, 32.0f);
        componentManager_->addComponent(player, playerCollider);

        // Add player to systems
        auto renderSystem = systemManager_->getSystem<RenderSystem>();
        auto inputSystem = systemManager_->getSystem<InputSystem>();
        auto movementSystem = systemManager_->getSystem<MovementSystem>();
        auto collisionSystem = systemManager_->getSystem<CollisionSystem>();

        renderSystem->addEntity(player);
        inputSystem->addEntity(player);
        movementSystem->addEntity(player);
        collisionSystem->addEntity(player);

        // Create platforms
        createPlatform(200.0f, 500.0f, 200.0f, 20.0f);
        createPlatform(500.0f, 450.0f, 150.0f, 20.0f);
        createPlatform(100.0f, 400.0f, 100.0f, 20.0f);
        createPlatform(0.0f, 580.0f, 800.0f, 20.0f);  // Ground

        std::cout << "Demo scene initialized!" << std::endl;
        std::cout << "Controls: A/D to move, Space to jump, ESC to exit" << std::endl;
    }

private:
    void createPlatform(float x, float y, float width, float height) {
        EntityID platform = entityManager_->createEntity();

        Transform platformTransform;
        platformTransform.position = sf::Vector2f(x, y);
        componentManager_->addComponent(platform, platformTransform);

        Sprite platformSprite;
        if (!platformSprite.loadTexture("assets/platform.png")) {
            // Create colored rectangle as fallback
            sf::RenderTexture renderTexture;
            renderTexture.create(static_cast<unsigned int>(width), static_cast<unsigned int>(height));
            renderTexture.clear(sf::Color(139, 69, 19));  // Brown
            renderTexture.display();
            platformSprite.texture = renderTexture.getTexture();
            platformSprite.sprite.setTexture(platformSprite.texture);
        }
        componentManager_->addComponent(platform, platformSprite);

        Collider platformCollider;
        platformCollider.size = sf::Vector2f(width, height);
        platformCollider.isStatic = true;
        componentManager_->addComponent(platform, platformCollider);

        auto renderSystem = systemManager_->getSystem<RenderSystem>();
        auto collisionSystem = systemManager_->getSystem<CollisionSystem>();

        renderSystem->addEntity(platform);
        collisionSystem->addEntity(platform);
    }
};

int main() {
    std::cout << "=== MiniEngine Demo ===" << std::endl;
    std::cout << "A simple 2D game engine framework" << std::endl;
    std::cout << std::endl;

    Engine engine;

    if (!engine.initialize(800, 600, "MiniEngine - 2D Game Framework Demo")) {
        std::cerr << "Failed to initialize engine!" << std::endl;
        return -1;
    }

    auto demoScene = std::make_shared<DemoScene>();
    engine.loadScene(demoScene);

    engine.run();

    std::cout << "Engine shutdown complete" << std::endl;
    return 0;
}
