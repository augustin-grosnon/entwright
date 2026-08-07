#pragma once

#include "ECS/Core/TypeID.hpp"
#include "ECS/Query/QueryPlan.hpp"
#include "ECS/Storage/IStorage.hpp"


namespace ECS
{


struct QueryContext
{
    const QueryPlan* plan{};

    const IStorage* storage{};

    TypeID storageType;
};


}
