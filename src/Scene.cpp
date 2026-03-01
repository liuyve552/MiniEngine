#include "Scene.hpp"
#include "Systems/RenderSystem.hpp"
#include "Systems/InputSystem.hpp"
#include "Systems/MovementSystem.hpp"
#include "Systems/CollisionSystem.hpp"
#include "Components/Transform.hpp"
#include "Components/Sprite.hpp"
#include "Components/Velocity.hpp"
#include "Components/Collider.hpp"

Scene::Scene() {
    entityManager_ = std::make_shared<EntityManager>();
    componentManager_ = std::make_shared<ComponentManager>();
    systemManager_ = std::make_shared<SystemManager>();
}

void Scene::initialize() {
    // Register components
    componentManager_->registerComponent<Transform>();
    componentManager_->registerComponent<Sprite>();
    componentManager_->registerComponent<Velocity>();
    componentManager_->registerComponent<Collider>();

    // Register systems
    auto renderSystem = systemManager_->registerSystem<RenderSystem>();
    renderSystem->setComponentManager(componentManager_);

    auto inputSystem = systemManager_->registerSystem<InputSystem>();
    inputSystem->setComponentManager(componentManager_);

    auto movementSystem = systemManager_->registerSystem<MovementSystem>();
    movementSystem->setComponentManager(componentManager_);

    auto collisionSystem = systemManager_->registerSystem<CollisionSystem>();
    collisionSystem->setComponentManager(componentManager_);
}

void Scene::handleEvent(const sf::Event& event) {
    // Handle scene-specific events
}

void Scene::update(float deltaTime) {
    systemManager_->updateAll(deltaTime);
}

void Scene::render(sf::RenderWindow& window) {
    auto renderSystem = systemManager_->getSystem<RenderSystem>();
    if (renderSystem) {
        renderSystem->render(window);
    }
}
