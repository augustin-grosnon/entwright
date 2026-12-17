#ifndef ECS_QUERY_QUERYCONTEXT_HPP
#define ECS_QUERY_QUERYCONTEXT_HPP

#include "ECS/Query/QueryPlan.hpp"
#include "ECS/Storage/IStorage.hpp"

namespace ECS
{

struct QueryContext
{
    const QueryPlan* plan{};

    const IStorage* storage{};
};

} // namespace ECS

#endif // ECS_QUERY_QUERYCONTEXT_HPP
