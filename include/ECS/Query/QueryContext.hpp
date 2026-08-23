#pragma once

#include "ECS/Query/QueryPlan.hpp"
#include "ECS/Storage/IStorage.hpp"


namespace ECS
{


struct QueryContext
{
    const QueryPlan* plan{};

    const IStorage* storage{};
};


}
