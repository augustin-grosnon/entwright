#pragma once

#include "ECS/Entity/Entity.hpp"


namespace ECS
{


class EntityAccess
{
public:

    virtual ~EntityAccess() = default;


    [[nodiscard]]
    virtual auto create()
        -> Entity = 0;
};


}
