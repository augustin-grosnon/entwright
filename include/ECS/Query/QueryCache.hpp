#ifndef ECS_QUERY_QUERYCACHE_HPP
#define ECS_QUERY_QUERYCACHE_HPP

#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Query/QueryPlan.hpp"

#include <memory>
#include <unordered_map>

namespace ECS
{

class QueryCache
{
public:

    [[nodiscard]]
    auto get(QueryDefinition definition) -> QueryPlan&;

private:

    std::unordered_map<QueryDefinition, std::unique_ptr<QueryPlan>> cache_;
};

} // namespace ECS

#endif // ECS_QUERY_QUERYCACHE_HPP
