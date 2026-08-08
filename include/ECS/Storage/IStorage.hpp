#pragma once

#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"

#include <cstddef>
#include <vector>


namespace ECS
{


class IStorage
{
public:

    virtual ~IStorage() = default;


    [[nodiscard]]
    virtual auto type() const
        -> TypeID = 0;


    virtual auto addRaw(
        Entity entity,
        void* component
    ) -> void = 0;


    virtual auto remove(
        Entity entity
    ) -> void = 0;


    [[nodiscard]]
    virtual auto contains(
        Entity entity
    ) const -> bool = 0;


    [[nodiscard]]
    virtual auto getRaw(
        Entity entity
    ) -> void* = 0;


    [[nodiscard]]
    virtual auto getRaw(
        Entity entity
    ) const -> const void* = 0;


    [[nodiscard]]
    virtual auto entities() const
        -> const std::vector<Entity>& = 0;


    [[nodiscard]]
    virtual auto size() const
        -> std::size_t = 0;
};


}
