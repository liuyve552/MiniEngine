# MiniEngine

A lightweight, extensible 2D game engine framework built with modern C++20 and SFML.

## Features

- **Entity-Component-System (ECS) Architecture**: Clean separation of data and logic
- **Core Systems**: Rendering, Input, Movement, Collision detection (AABB)
- **Scene Management**: Easy scene loading and switching
- **Resource Management**: Texture and audio asset loading
- **2D Camera**: Follow and zoom capabilities
- **Demo Game**: Playable platformer demo with player movement, jumping, and collision

## Architecture Overview

```
┌─────────────────────────────────────────┐
│           Engine (Main Loop)            │
│  ┌───────────────────────────────────┐  │
│  │      Scene Manager                │  │
│  │  ┌─────────────────────────────┐  │  │
│  │  │   Entity-Component-System   │  │  │
│  │  │  ┌──────────┐ ┌──────────┐  │  │  │
│  │  │  │ Entities │ │Components│  │  │  │
│  │  │  └──────────┘ └──────────┘  │  │  │
│  │  │  ┌──────────────────────┐   │  │  │
│  │  │  │  Systems (Update)    │   │  │  │
│  │  │  │ - Render             │   │  │  │
│  │  │  │ - Input              │   │  │  │
│  │  │  │ - Movement           │   │  │  │
│  │  │  │ - Collision          │   │  │  │
│  │  │  └──────────────────────┘   │  │  │
│  │  └─────────────────────────────┘  │  │
│  └───────────────────────────────────┘  │
└─────────────────────────────────────────┘
```

## Build Instructions (Windows)

### Prerequisites

1. **CMake** (3.16+): Download from https://cmake.org/download/
2. **Visual Studio 2019+** or **MinGW-w64**
3. **SFML 2.6+**: Download from https://www.sfml-dev.org/download.php

### SFML Setup

1. Download SFML 2.6.1 for Visual Studio (or MinGW)
2. Extract to `C:\SFML-2.6.1\`
3. Update `CMakeLists.txt` if your SFML path differs

### Build Steps

```bash
cd D:\C++\MiniEngine
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

Or for MinGW:
```bash
cmake .. -G "MinGW Makefiles"
cmake --build .
```

### Run the Demo

```bash
cd build\Release  # or build\ for MinGW
.\MiniEngine.exe
```

## Controls

- **A/D**: Move left/right
- **Space**: Jump
- **ESC**: Exit game

## How to Extend

### Adding a New Component

```cpp
// src/Components/Health.hpp
#pragma once
#include "Component.hpp"

struct Health : public Component {
    int current = 100;
    int maximum = 100;
};
```

### Adding a New System

```cpp
// src/Systems/HealthSystem.hpp
#pragma once
#include "System.hpp"

class HealthSystem : public System {
public:
    void update(float deltaTime) override {
        // Process entities with Health component
        for (auto entity : entities) {
            auto health = entity->getComponent<Health>();
            if (health->current <= 0) {
                // Handle death
            }
        }
    }
};
```

### Register in Engine

```cpp
// In Engine.cpp or Scene.cpp
componentManager->registerComponent<Health>();
systemManager->registerSystem<HealthSystem>();
```

## Project Structure

```
MiniEngine/
├── CMakeLists.txt
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   ├── main.cpp
│   ├── Engine.hpp/cpp
│   ├── Scene.hpp/cpp
│   ├── ECS/
│   │   ├── Entity.hpp/cpp
│   │   ├── Component.hpp/cpp
│   │   ├── System.hpp/cpp
│   │   ├── EntityManager.hpp/cpp
│   │   ├── ComponentManager.hpp/cpp
│   │   └── SystemManager.hpp/cpp
│   ├── Systems/
│   │   ├── RenderSystem.hpp/cpp
│   │   ├── InputSystem.hpp/cpp
│   │   ├── MovementSystem.hpp/cpp
│   │   └── CollisionSystem.hpp/cpp
│   └── Components/
│       ├── Transform.hpp
│       ├── Sprite.hpp
│       ├── Velocity.hpp
│       └── Collider.hpp
├── assets/
│   ├── player.png
│   ├── platform.png
│   └── item.png
└── build/
```

## License

MIT License - See LICENSE file for details

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues.

## Future Enhancements

- Animation system
- Particle effects
- Audio manager
- Tilemap support
- Physics engine integration
- Level editor

---

**Screenshot Placeholder**: ![Demo Screenshot](docs/screenshot.png)

**GIF Placeholder**: ![Demo Gameplay](docs/demo.gif)
