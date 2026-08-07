#pragma once

#include "ECS/Entity.hpp"

namespace ECS
{


class ComponentStorageBase
{
public:

    virtual ~ComponentStorageBase() = default;


    virtual void remove(
        Entity entity
    ) = 0;


    virtual bool contains(
        Entity entity
    ) const = 0;
};


}
