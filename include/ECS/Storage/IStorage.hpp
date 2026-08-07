#pragma once

#include "ECS/Entity.hpp"

#include <cstddef>
#include <vector>


namespace ECS
{


class IStorage
{
public:

    virtual ~IStorage() = default;


    virtual auto remove(
        Entity entity
    ) -> void = 0;


    [[nodiscard]]
    virtual auto contains(
        Entity entity
    ) const -> bool = 0;


    [[nodiscard]]
    virtual auto entities() const
        -> const std::vector<Entity>& = 0;


    [[nodiscard]]
    virtual auto size() const
        -> std::size_t = 0;
};


}
