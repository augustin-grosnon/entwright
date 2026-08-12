cmake_minimum_required(VERSION 3.25)

project(
    ECSGameEngine
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(
    ECSGameEngine
    STATIC
)

target_sources(
    ECSGameEngine
    PRIVATE
        src/Core/UUID.cpp


        src/ECS/World.cpp

        src/ECS/Core/TypeRegistry.cpp

        src/ECS/Entity/EntityManager.cpp
        src/ECS/Entity/EntitySignatures.cpp
        src/ECS/Entity/EntityLayers.cpp

        src/ECS/Component/ComponentManager.cpp

        src/ECS/Command/CommandBuffer.cpp

        src/ECS/Storage/StorageRegistry.cpp

        src/ECS/Query/QueryCache.cpp
        src/ECS/Query/QueryExecutor.cpp

        src/ECS/System/Scheduler.cpp

        src/ECS/Resource/ResourceRegistry.cpp

        src/ECS/Event/EventBus.cpp

        src/ECS/Asset/AssetRegistry.cpp
        src/ECS/Asset/AssetManager.cpp
        src/ECS/Asset/AssetLoader.cpp

        src/ECS/Scene/LayerManager.cpp
        src/ECS/Scene/SceneManager.cpp

        src/ECS/Relationship/RelationshipManager.cpp
)

target_include_directories(
    ECSGameEngine
    PUBLIC
        include
)

target_compile_features(
    ECSGameEngine
    PUBLIC
        cxx_std_23
)

if (MSVC)
    target_compile_options(
        ECSGameEngine
        PRIVATE
            /W4
    )
else()
    target_compile_options(
        ECSGameEngine
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()


option(
    ECS_BUILD_TESTS
    "Build tests"
    OFF
)

if (ECS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
