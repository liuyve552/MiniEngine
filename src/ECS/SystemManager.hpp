#pragma once

#include <memory>
#include <unordered_map>
#include <typeindex>
#include "System.hpp"

/**
 * @brief Manages all systems in the engine
 */
class SystemManager {
public:
    /**
     * @brief Register a system
     */
    template<typename T>
    std::shared_ptr<T> registerSystem() {
        std::type_index typeIndex = std::type_index(typeid(T));
        auto system = std::make_shared<T>();
        systems_[typeIndex] = system;
        return system;
    }

    /**
     * @brief Get a registered system
     */
    template<typename T>
    std::shared_ptr<T> getSystem() {
        std::type_index typeIndex = std::type_index(typeid(T));
        return std::static_pointer_cast<T>(systems_[typeIndex]);
    }

    /**
     * @brief Update all systems
     */
    void updateAll(float deltaTime) {
        for (auto& pair : systems_) {
            pair.second->update(deltaTime);
        }
    }

private:
    std::unordered_map<std::type_index, std::shared_ptr<System>> systems_;
};
