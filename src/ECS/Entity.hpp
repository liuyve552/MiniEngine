#pragma once

#include <cstdint>

using EntityID = std::uint32_t;
constexpr EntityID MAX_ENTITIES = 5000;

/**
 * @brief Entity class representing a game object
 */
class Entity {
public:
    explicit Entity(EntityID id) : id_(id) {}

    EntityID getID() const { return id_; }

    bool operator==(const Entity& other) const {
        return id_ == other.id_;
    }

private:
    EntityID id_;
};
