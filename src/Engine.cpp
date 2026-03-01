#include "Engine.hpp"
#include <iostream>

Engine::Engine() = default;

Engine::~Engine() {
    if (window_.isOpen()) {
        window_.close();
    }
}

bool Engine::initialize(unsigned int width, unsigned int height, const std::string& title) {
    window_.create(sf::VideoMode(width, height), title, sf::Style::Close);
    window_.setFramerateLimit(60);

    if (!window_.isOpen()) {
        std::cerr << "Failed to create window!" << std::endl;
        return false;
    }

    std::cout << "Engine initialized successfully" << std::endl;
    return true;
}

void Engine::run() {
    clock_.restart();

    while (window_.isOpen()) {
        float frameTime = clock_.restart().asSeconds();
        accumulator_ += frameTime;

        processEvents();

        // Fixed timestep update
        while (accumulator_ >= fixedTimeStep_) {
            update(fixedTimeStep_);
            accumulator_ -= fixedTimeStep_;
        }

        render();
    }
}

void Engine::loadScene(std::shared_ptr<Scene> scene) {
    currentScene_ = scene;
    if (currentScene_) {
        currentScene_->initialize();
    }
}

void Engine::processEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            window_.close();
        }

        if (currentScene_) {
            currentScene_->handleEvent(event);
        }
    }
}

void Engine::update(float deltaTime) {
    if (currentScene_) {
        currentScene_->update(deltaTime);
    }
}

void Engine::render() {
    window_.clear(sf::Color(100, 149, 237));  // Cornflower blue

    if (currentScene_) {
        currentScene_->render(window_);
    }

    window_.display();
}
