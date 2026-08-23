#pragma once

#include "ECS/Component/Component.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryContext.hpp"
#include "ECS/Query/QueryIterator.hpp"

#include <tuple>


namespace ECS
{


template<typename RequiredTuple, typename OptionalTuple>
class Query;


/*
    A query must never outlive the World from which it was created. // TODO: apply this comment to all related element of the engine that has the same constraint
*/
template<Component... Required, Component... Optional>
class Query<
    std::tuple<Required...>,
    std::tuple<Optional...>
>
{
public:

    using Iterator =
        QueryIterator<
            std::tuple<Required...>,
            std::tuple<Optional...>
        >;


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
        -> Iterator
    {
        return Iterator(
            access_,
            context_,
            0
        );
    }


    [[nodiscard]]
    auto end()
        -> Iterator
    {
        return Iterator(
            access_,
            context_,
            context_.storage != nullptr
                ? context_.storage->size()
                : 0
        );
    }


private:

    QueryAccess& access_;

    QueryContext context_;
};


}
