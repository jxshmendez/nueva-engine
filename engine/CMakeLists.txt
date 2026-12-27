find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

set(ASSETS_DIR "${CMAKE_SOURCE_DIR}/assets")

option(BUILD_UNIT_TESTS OFF)
option(BUILD_BULLET2_DEMOS OFF)
option(BUILD_EXTRAS OFF)
option(BUILD_SHARED_LIBS OFF)

configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/config.h.in
  ${CMAKE_CURRENT_BINARY_DIR}/config.h
)

add_library(Engine
        source/Common.hpp
        source/Engine.hpp
        source/Engine.cpp
        source/Application.hpp
        source/Application.cpp
        source/input/InputManager.hpp
        source/input/InputManager.cpp
        source/graphics/ShaderProgram.hpp
        source/graphics/ShaderProgram.cpp
        source/graphics/GraphicsAPI.hpp
        source/graphics/GraphicsAPI.cpp
        source/graphics/Texture.hpp
        source/graphics/Texture.cpp
        source/render/Material.hpp
        source/render/Material.cpp
        source/render/Mesh.hpp
        source/render/Mesh.cpp
        source/render/RenderQueue.hpp
        source/render/RenderQueue.cpp
        source/scene/GameObject.hpp
        source/scene/GameObject.cpp
        source/scene/Scene.hpp
        source/scene/Scene.cpp
        source/scene/Component.hpp
        source/scene/Component.cpp
        source/scene/components/MeshComponent.hpp
        source/scene/components/MeshComponent.cpp
        source/scene/components/CameraComponent.hpp
        source/scene/components/CameraComponent.cpp
        source/scene/components/PlayerControllerComponent.hpp
        source/scene/components/PlayerControllerComponent.cpp
        source/scene/components/LightComponent.hpp
        source/scene/components/LightComponent.cpp
        source/scene/components/AnimationComponent.hpp
        source/scene/components/AnimationComponent.cpp
        source/scene/components/PhysicsComponent.hpp
        source/scene/components/PhysicsComponent.cpp
        source/physics/PhysicsManager.hpp
        source/physics/PhysicsManager.cpp
        source/physics/Collider.hpp
        source/physics/Collider.cpp
        source/physics/RigidBody.hpp
        source/physics/RigidBody.cpp
        source/physics/KinematicCharacterController.hpp
        source/physics/KinematicCharacterController.cpp
        source/eng.hpp
        source/io/FileSystem.hpp
        source/io/FileSystem.cpp
        vendor/include/glad.c
        vendor/include/stb_image.cpp
)

set(BULLET_VERSION 3.25)
set(BULLET_DIR ${CMAKE_CURRENT_SOURCE_DIR}/vendor/include/BulletPhysics)

include_directories(${BULLET_DIR})
add_subdirectory(${BULLET_DIR}/LinearMath)
add_subdirectory(${BULLET_DIR}/BulletCollision)
add_subdirectory(${BULLET_DIR}/BulletDynamics)

target_include_directories(Engine PUBLIC ${BULLET_DIR})

target_include_directories(Engine PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/source
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor/include
)

target_include_directories(Engine PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

target_link_libraries(Engine PUBLIC
        OpenGL::GL
        glfw
        BulletDynamics
        BulletCollision
        LinearMath
)
