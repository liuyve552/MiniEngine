#pragma once

#include <queue>
#include <array>
#include "Entity.hpp"

/**
 * @brief Manages entity creation and destruction
 */
class EntityManager {
public:
    EntityManager();

    /**
     * @brief Create a new entity
     * @return EntityID of the created entity
     */
    EntityID createEntity();

    /**
     * @brief Destroy an entity
     * @param entity EntityID to destroy
     */
    void destroyEntity(EntityID entity);

    /**
     * @brief Get total number of living entities
     */
    std::uint32_t getLivingEntityCount() const {
        return livingEntityCount_;
    }

private:
    std::queue<EntityID> availableEntities_;
    std::array<bool, MAX_ENTITIES> entityActive_;
    std::uint32_t livingEntityCount_;
};
