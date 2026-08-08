#pragma once

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"


namespace ECS
{


class QueryAccess
{
public:

    virtual ~QueryAccess() = default;


    [[nodiscard]]
    virtual auto signature(
        Entity entity
    ) const -> const ComponentMask& = 0;


    virtual auto getComponent(
        Entity entity,
        TypeID type
    ) -> void* = 0;


    template<typename Component>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> Component&
    {
        return *static_cast<Component*>(
            getComponent(
                entity,
                TypeRegistry::id<Component>()
            )
        );
    }
};


}
