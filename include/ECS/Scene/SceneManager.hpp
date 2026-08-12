#pragma once

#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Scene.hpp"
#include "ECS/Scene/SceneHandle.hpp"

#include <cassert>
#include <cstddef>
#include <optional>
#include <unordered_map>
#include <vector>


namespace ECS
{


class SceneManager
{
private:

    struct SceneEntry
    {
        Scene scene;

        SceneGeneration generation = 1;
    };


    struct EntityMembership
    {
        SceneHandle scene;

        std::size_t position = 0;
    };


public:

    SceneManager() = default;


    SceneManager(
        const SceneManager&
    ) = delete;


    SceneManager(
        SceneManager&&
    ) noexcept = default;


    auto operator=(
        const SceneManager&
    ) -> SceneManager& = delete;


    auto operator=(
        SceneManager&&
    ) noexcept -> SceneManager& = default;


    ~SceneManager() = default;


    [[nodiscard]]
    auto create()
        -> SceneHandle;


    [[nodiscard]]
    auto isValid(
        SceneHandle scene
    ) const -> bool;


    [[nodiscard]]
    auto get(
        SceneHandle scene
    ) -> Scene&;


    [[nodiscard]]
    auto get(
        SceneHandle scene
    ) const -> const Scene&;


    auto activate(
        SceneHandle scene
    ) -> void;


    auto pause(
        SceneHandle scene
    ) -> void;


    [[nodiscard]]
    auto isActive(
        SceneHandle scene
    ) const -> bool;


    auto assign(
        Entity entity,
        SceneHandle scene
    ) -> void;


    auto remove(
        Entity entity
    ) -> void;


    [[nodiscard]]
    auto scene(
        Entity entity
    ) const -> std::optional<SceneHandle>;


    [[nodiscard]]
    auto entities(
        SceneHandle scene
    ) const
        -> const std::vector<Entity>&;


    [[nodiscard]]
    auto size() const
        -> std::size_t;


private:

    [[nodiscard]]
    auto acquireSlot()
        -> SceneIndex;


    auto removeFromScene(
        Entity entity,
        EntityMembership membership
    ) -> void;


    std::vector<SceneEntry> scenes_;

    std::vector<SceneIndex> freeSlots_;

    std::unordered_map<
        Entity,
        EntityMembership
    > memberships_;
};


}
