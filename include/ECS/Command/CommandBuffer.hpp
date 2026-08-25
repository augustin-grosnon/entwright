#pragma once

#include "ECS/Component/Component.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/World/World.hpp"

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>


namespace ECS
{


class CommandBuffer
{
public:

    CommandBuffer() = default;

    CommandBuffer(
        const CommandBuffer&
    ) = delete;

    CommandBuffer(
        CommandBuffer&&
    ) noexcept = default;

    auto operator=(
        const CommandBuffer&
    ) -> CommandBuffer& = delete;

    auto operator=(
        CommandBuffer&&
    ) noexcept -> CommandBuffer& = default;

    ~CommandBuffer() = default;


    template<Component Component>
    auto add(
        Entity entity,
        Component component
    ) -> void
    {
        commands_.emplace_back(
            [
                entity,
                component = std::move(component)
            ](
                World& world
            ) mutable -> auto
            {
                world.add<Component>(
                    entity,
                    std::move(component)
                );
            }
        );
    }


    template<Component Component>
    auto replace(
        Entity entity,
        Component component
    ) -> void
    {
        commands_.emplace_back(
            [
                entity,
                component = std::move(component)
            ](
                World& world
            ) mutable -> auto
            {
                world.replace<Component>(
                    entity,
                    std::move(component)
                );
            }
        );
    }


    template<Component Component>
    auto remove(
        Entity entity
    ) -> void
    {
        commands_.emplace_back(
            [
                entity
            ](
                World& world
            ) -> auto
            {
                world.remove<Component>(
                    entity
                );
            }
        );
    }


    auto destroy(
        Entity entity
    ) -> void
    {
        commands_.emplace_back(
            [
                entity
            ](
                World& world
            ) -> void
            {
                world.destroy(
                    entity
                );
            }
        );
    }


    auto setParent(
        Entity child,
        Entity parent
    ) -> void
    {
        commands_.emplace_back(
            [
                child,
                parent
            ](
                World& world
            ) -> void
            {
                world.setParent(
                    child,
                    parent
                );
            }
        );
    }


    auto detach(
        Entity child
    ) -> void
    {
        commands_.emplace_back(
            [
                child
            ](
                World& world
            ) -> void
            {
                world.detach(
                    child
                );
            }
        );
    }


    auto setScene(
        Entity entity,
        SceneHandle scene
    ) -> void
    {
        commands_.emplace_back(
            [
                entity,
                scene
            ](
                World& world
            ) -> void
            {
                world.setScene(
                    entity,
                    scene
                );
            }
        );
    }


    auto removeFromScene(
        Entity entity
    ) -> void
    {
        commands_.emplace_back(
            [
                entity
            ](
                World& world
            ) -> void
            {
                world.removeFromScene(
                    entity
                );
            }
        );
    }


    auto setLayer(
        Entity entity,
        LayerID layer
    ) -> void
    {
        commands_.emplace_back(
            [
                entity,
                layer
            ](
                World& world
            ) -> void
            {
                world.setLayer(
                    entity,
                    layer
                );
            }
        );
    }


    auto execute(
        World& world
    ) -> void;


    auto clear() -> void;


    [[nodiscard]]
    auto empty() const -> bool;


    [[nodiscard]]
    auto size() const -> std::size_t;


private:

    std::vector<
        std::move_only_function<
            void(World&)
        >
    > commands_;
};


}
