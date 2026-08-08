#pragma once

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Query/Query.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Query/QueryExecutor.hpp"


namespace ECS
{


template<typename... Components>
class QueryBuilder
{
public:

    QueryBuilder(
        QueryAccess& access,
        QueryCache& cache,
        QueryExecutor& executor
    )
        :
        access_(access),
        cache_(cache),
        executor_(executor)
    {
        (
            required_.set(
                TypeRegistry::id<Components>()
            ),
            ...
        );
    }


    template<typename... Excluded>
    auto exclude()
        -> QueryBuilder&
    {
        (
            excluded_.set(
                TypeRegistry::id<Excluded>()
            ),
            ...
        );


        return *this;
    }


    [[nodiscard]]
    auto build()
        -> Query<Components...>
    {
        const auto& plan =
            cache_.get(
                QueryDefinition{
                    .required = required_,
                    .excluded = excluded_
                }
            );


        return Query<Components...>(
            access_,
            executor_.execute(plan)
        );
    }


private:

    QueryAccess& access_;

    QueryCache& cache_;

    QueryExecutor& executor_;


    ComponentMask required_;

    ComponentMask excluded_;
};


}
