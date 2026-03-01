#include "EntityManager.hpp"
#include <cassert>

EntityManager::EntityManager() : livingEntityCount_(0) {
    // Initialize available entities queue
    for (EntityID entity = 0; entity < MAX_ENTITIES; ++entity) {
        availableEntities_.push(entity);
        entityActive_[entity] = false;
    }
}

EntityID EntityManager::createEntity() {
    assert(livingEntityCount_ < MAX_ENTITIES && "Too many entities!");

    EntityID id = availableEntities_.front();
    availableEntities_.pop();
    entityActive_[id] = true;
    ++livingEntityCount_;

    return id;
}

void EntityManager::destroyEntity(EntityID entity) {
    assert(entity < MAX_ENTITIES && "Entity out of range!");
    assert(entityActive_[entity] && "Entity already destroyed!");

    entityActive_[entity] = false;
    availableEntities_.push(entity);
    --livingEntityCount_;
}
