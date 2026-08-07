#pragma once

#include "ECS/Storage/IStorage.hpp"
#include "ECS/Query/QueryPlan.hpp"


namespace ECS
{


struct QueryContext
{
    const QueryPlan* plan{};

    const IStorage* storage{};
};


}
