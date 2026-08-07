#pragma once

#include "ECS/Entity.hpp"
#include "ECS/Query/QueryAccess.hpp"


namespace ECS
{


class ComponentStorageBase :
    public QueryAccess
{
public:

    ~ComponentStorageBase() override = default;


    virtual void remove(
        Entity entity
    ) = 0;


    [[nodiscard]]
    virtual auto contains(
        Entity entity
    ) const -> bool = 0;
};


}
