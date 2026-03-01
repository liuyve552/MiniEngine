#pragma once

#include <cstdint>

using ComponentType = std::uint8_t;
constexpr ComponentType MAX_COMPONENTS = 32;

/**
 * @brief Base component class
 */
struct Component {
    virtual ~Component() = default;
};
