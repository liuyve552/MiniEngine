cmake_minimum_required(VERSION 3.16)
project(MiniEngine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SFML configuration
set(SFML_DIR "C:/SFML-2.6.1/lib/cmake/SFML" CACHE PATH "Path to SFML CMake config")
find_package(SFML 2.6 COMPONENTS system window graphics audio REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/Engine.cpp
    src/Scene.cpp
    src/ECS/Entity.cpp
    src/ECS/Component.cpp
    src/ECS/System.cpp
    src/ECS/EntityManager.cpp
    src/ECS/ComponentManager.cpp
    src/ECS/SystemManager.cpp
    src/Systems/RenderSystem.cpp
    src/Systems/InputSystem.cpp
    src/Systems/MovementSystem.cpp
    src/Systems/CollisionSystem.cpp
)

# Executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/ECS
    ${CMAKE_SOURCE_DIR}/src/Systems
    ${CMAKE_SOURCE_DIR}/src/Components
)

# Link SFML
target_link_libraries(${PROJECT_NAME} PRIVATE
    sfml-system
    sfml-window
    sfml-graphics
    sfml-audio
)

# Copy assets to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)

# Windows-specific: copy SFML DLLs
if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-system>
        $<TARGET_FILE:sfml-window>
        $<TARGET_FILE:sfml-graphics>
        $<TARGET_FILE:sfml-audio>
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()
