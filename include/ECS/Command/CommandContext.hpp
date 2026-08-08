#pragma once

#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"


namespace ECS
{


class CommandContext
{
public:

    virtual ~CommandContext() = default;


    virtual auto destroy(
        Entity entity
    ) -> void = 0;


    virtual auto addRaw(
        Entity entity,
        TypeID type,
        void* component
    ) -> void = 0;


    virtual auto remove(
        Entity entity,
        TypeID type
    ) -> void = 0;
};


}
