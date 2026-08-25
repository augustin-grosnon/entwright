#pragma once

#include "ECS/Command/Command.hpp"
#include "ECS/Component/Component.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/World/World.hpp"

#include <cstddef>
#include <memory>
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
        commands_.push_back(
            std::make_unique<
                AddCommand<Component>
            >(
                entity,
                std::move(component)
            )
        );
    }


    template<Component Component>
    auto replace(
        Entity entity,
        Component component
    ) -> void
    {
        commands_.push_back(
            std::make_unique<
                ReplaceCommand<Component>
            >(
                entity,
                std::move(component)
            )
        );
    }


    template<Component Component>
    auto remove(
        Entity entity
    ) -> void
    {
        commands_.push_back(
            std::make_unique<
                RemoveCommand<Component>
            >(
                entity
            )
        );
    }


    auto destroy(
        Entity entity
    ) -> void
    {
        commands_.push_back(
            std::make_unique<
                DestroyCommand
            >(
                entity
            )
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
        std::unique_ptr<Command>
    > commands_;
};


template<Component Component>
auto AddCommand<Component>::execute(
    World& world
) -> void
{
    world.add<Component>(
        entity_,
        std::move(component_)
    );
}


template<Component Component>
auto ReplaceCommand<Component>::execute(
    World& world
) -> void
{
    world.replace<Component>(
        entity_,
        std::move(component_)
    );
}


template<Component Component>
auto RemoveCommand<Component>::execute(
    World& world
) -> void
{
    world.remove<Component>(
        entity_
    );
}


inline auto DestroyCommand::execute(
    World& world
) -> void
{
    world.destroy(
        entity_
    );
}


}
