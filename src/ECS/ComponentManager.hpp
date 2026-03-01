#pragma once

#include <memory>
#include <unordered_map>
#include <typeindex>
#include <array>
#include "Entity.hpp"
#include "Component.hpp"

/**
 * @brief Manages all components for entities
 */
class ComponentManager {
public:
    /**
     * @brief Register a component type
     */
    template<typename T>
    void registerComponent() {
        std::type_index typeIndex = std::type_index(typeid(T));
        componentArrays_[typeIndex] = std::make_shared<ComponentArray<T>>();
    }

    /**
     * @brief Add a component to an entity
     */
    template<typename T>
    void addComponent(EntityID entity, T component) {
        getComponentArray<T>()->insertData(entity, component);
    }

    /**
     * @brief Remove a component from an entity
     */
    template<typename T>
    void removeComponent(EntityID entity) {
        getComponentArray<T>()->removeData(entity);
    }

    /**
     * @brief Get a component from an entity
     */
    template<typename T>
    T* getComponent(EntityID entity) {
        return getComponentArray<T>()->getData(entity);
    }

    /**
     * @brief Check if entity has a component
     */
    template<typename T>
    bool hasComponent(EntityID entity) {
        return getComponentArray<T>()->hasData(entity);
    }

    /**
     * @brief Called when an entity is destroyed
     */
    void entityDestroyed(EntityID entity) {
        for (auto& pair : componentArrays_) {
            pair.second->entityDestroyed(entity);
        }
    }

private:
    // Interface for component arrays
    class IComponentArray {
    public:
        virtual ~IComponentArray() = default;
        virtual void entityDestroyed(EntityID entity) = 0;
    };

    // Component array implementation
    template<typename T>
    class ComponentArray : public IComponentArray {
    public:
        void insertData(EntityID entity, T component) {
            entityToIndex_[entity] = size_;
            indexToEntity_[size_] = entity;
            componentArray_[size_] = component;
            ++size_;
        }

        void removeData(EntityID entity) {
            if (entityToIndex_.find(entity) == entityToIndex_.end()) {
                return;
            }

            size_t indexOfRemovedEntity = entityToIndex_[entity];
            size_t indexOfLastElement = size_ - 1;
            componentArray_[indexOfRemovedEntity] = componentArray_[indexOfLastElement];

            EntityID entityOfLastElement = indexToEntity_[indexOfLastElement];
            entityToIndex_[entityOfLastElement] = indexOfRemovedEntity;
            indexToEntity_[indexOfRemovedEntity] = entityOfLastElement;

            entityToIndex_.erase(entity);
            indexToEntity_.erase(indexOfLastElement);

            --size_;
        }

        T* getData(EntityID entity) {
            if (entityToIndex_.find(entity) == entityToIndex_.end()) {
                return nullptr;
            }
            return &componentArray_[entityToIndex_[entity]];
        }

        bool hasData(EntityID entity) {
            return entityToIndex_.find(entity) != entityToIndex_.end();
        }

        void entityDestroyed(EntityID entity) override {
            if (entityToIndex_.find(entity) != entityToIndex_.end()) {
                removeData(entity);
            }
        }

    private:
        std::array<T, MAX_ENTITIES> componentArray_;
        std::unordered_map<EntityID, size_t> entityToIndex_;
        std::unordered_map<size_t, EntityID> indexToEntity_;
        size_t size_ = 0;
    };

    template<typename T>
    std::shared_ptr<ComponentArray<T>> getComponentArray() {
        std::type_index typeIndex = std::type_index(typeid(T));
        return std::static_pointer_cast<ComponentArray<T>>(componentArrays_[typeIndex]);
    }

    std::unordered_map<std::type_index, std::shared_ptr<IComponentArray>> componentArrays_;
};
