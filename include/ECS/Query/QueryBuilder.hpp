#pragma once

#include "ECS/Core/Signature.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Query/QueryPlan.hpp"


namespace ECS
{


template<typename... Components>
class QueryBuilder
{
public:

    explicit QueryBuilder(
        QueryCache& cache
    )
        :
        cache_(cache)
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
    auto build() // TODO: the final API should not show QueryPlan to the user
        -> QueryPlan&
    {
        return cache_.get(
            QueryDefinition{
                .required = required_,
                .excluded = excluded_
            }
        );
    }


private:

    QueryCache& cache_;


    ComponentMask required_;

    ComponentMask excluded_;
};


}
