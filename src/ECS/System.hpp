#pragma once

#include <set>
#include "Entity.hpp"

/**
 * @brief Base system class for processing entities
 */
class System {
public:
    virtual ~System() = default;

    /**
     * @brief Update system logic
     * @param deltaTime Time since last frame
     */
    virtual void update(float deltaTime) = 0;

    /**
     * @brief Add entity to this system
     */
    void addEntity(EntityID entity) {
        entities_.insert(entity);
    }

    /**
     * @brief Remove entity from this system
     */
    void removeEntity(EntityID entity) {
        entities_.erase(entity);
    }

    /**
     * @brief Get all entities managed by this system
     */
    const std::set<EntityID>& getEntities() const {
        return entities_;
    }

protected:
    std::set<EntityID> entities_;
};
