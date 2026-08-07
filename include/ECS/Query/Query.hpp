#pragma once

#include "ECS/Query/QueryContext.hpp"
#include "ECS/Query/QueryIterator.hpp"


namespace ECS
{


class World;


template<typename... Components>
class Query
{
public:

    Query(
        World& world,
        QueryContext context
    )
        :
        world_(world),
        context_(context)
    {
    }


    [[nodiscard]]
    auto begin()
        -> class QueryIterator<Components...>;


    [[nodiscard]]
    auto end()
        -> class QueryIterator<Components...>;


private:

    World& world_;

    QueryContext context_;
};


template<typename... Components>
auto Query<Components...>::begin()
    -> QueryIterator<Components...>
{
    return QueryIterator<Components...>(
        world_,
        context_,
        0
    );
}


template<typename... Components>
auto Query<Components...>::end()
    -> QueryIterator<Components...>
{
    return QueryIterator<Components...>(
        world_,
        context_,
        (context_.storage != nullptr)
            ? context_.storage->size()
            : 0
    );
}


}
