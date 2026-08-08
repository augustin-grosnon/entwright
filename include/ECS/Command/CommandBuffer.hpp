#pragma once

#include "ECS/Command/Command.hpp"
#include "ECS/Command/CommandContext.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"

#include <memory>
#include <utility>
#include <vector>


namespace ECS
{


class CommandBuffer
{
public:

    auto clear()
        -> void;


    auto execute(
        CommandContext& context
    ) -> void;


    auto destroy(
        Entity entity
    ) -> void;


    template<typename Component>
    auto add(
        Entity entity,
        Component component
    ) -> void;


    template<typename Component>
    auto remove(
        Entity entity
    ) -> void;


private:

    std::vector<Command> commands_;
};


template<typename Component>
auto CommandBuffer::add(
    Entity entity,
    Component component
) -> void
{
    auto value =
        std::make_shared<Component>(
            std::move(component)
        );


    commands_.emplace_back(
        [
            entity,
            value = std::move(value)
        ](CommandContext& context)
        {
            context.addRaw(
                entity,
                TypeRegistry::id<Component>(),
                value.get()
            );
        }
    );
}


template<typename Component>
auto CommandBuffer::remove(
    Entity entity
) -> void
{
    commands_.emplace_back(
        [
            entity
        ](CommandContext& context)
        {
            context.remove(
                entity,
                TypeRegistry::id<Component>()
            );
        }
    );
}


}
