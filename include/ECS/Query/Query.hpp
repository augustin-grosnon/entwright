#pragma once

#include "ECS/Query/QueryAccess.hpp"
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
        QueryAccess& access,
        QueryContext context
    )
        :
        access_(access),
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

    QueryAccess& access_;

    QueryContext context_;
};


template<typename... Components>
auto Query<Components...>::begin()
    -> QueryIterator<Components...>
{
    return QueryIterator<Components...>(
        access_,
        context_,
        0
    );
}


template<typename... Components>
auto Query<Components...>::end()
    -> QueryIterator<Components...>
{
    return QueryIterator<Components...>(
        access_,
        context_,
        (context_.storage != nullptr)
            ? context_.storage->size()
            : 0
    );
}


}
