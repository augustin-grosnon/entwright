#pragma once

#include "ECS/Entity.hpp"

#include <cstddef>
#include <vector>


namespace ECS
{


class QueryAccess
{
public:

    virtual ~QueryAccess() = default;


    [[nodiscard]]
    virtual auto entities() const
        -> const std::vector<Entity>& = 0;


    [[nodiscard]]
    virtual auto size() const
        -> std::size_t = 0;
};


}
