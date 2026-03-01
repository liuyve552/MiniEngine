#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "Scene.hpp"

/**
 * @brief Main engine class that manages the game loop and window
 */
class Engine {
public:
    Engine();
    ~Engine();

    /**
     * @brief Initialize the engine and create window
     * @param width Window width
     * @param height Window height
     * @param title Window title
     * @return true if initialization succeeded
     */
    bool initialize(unsigned int width, unsigned int height, const std::string& title);

    /**
     * @brief Run the main game loop
     */
    void run();

    /**
     * @brief Load and set the current scene
     * @param scene Shared pointer to the scene
     */
    void loadScene(std::shared_ptr<Scene> scene);

    /**
     * @brief Get the render window
     * @return Reference to the SFML window
     */
    sf::RenderWindow& getWindow() { return window_; }

private:
    void processEvents();
    void update(float deltaTime);
    void render();

    sf::RenderWindow window_;
    std::shared_ptr<Scene> currentScene_;
    sf::Clock clock_;
    const float fixedTimeStep_ = 1.0f / 60.0f;  // 60 FPS
    float accumulator_ = 0.0f;
};
