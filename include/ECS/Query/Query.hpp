#ifndef ECS_QUERY_QUERY_HPP
#define ECS_QUERY_QUERY_HPP

#include "ECS/Component/Component.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryContext.hpp"
#include "ECS/Query/QueryFlag.hpp"
#include "ECS/Query/QueryIterator.hpp"

#include <tuple>

namespace ECS
{

template <typename RequiredTuple, typename OptionalTuple, QueryFlag Flags = QueryFlag::None>
class Query;

/*
    A query must never outlive the World from which it was created. // TODO: apply this comment to
   all related element of the engine that has the same constraint
*/
template <Component... Required, Component... Optional, QueryFlag Flags>
class Query<std::tuple<Required...>, std::tuple<Optional...>, Flags>
{
public:

    using Iterator = QueryIterator<std::tuple<Required...>, std::tuple<Optional...>, Flags>;

    Query(
        QueryAccess& access, QueryContext context
    )
        : access_(access)
        , context_(context)
    {
    }

    [[nodiscard]]
    auto begin() -> Iterator
    {
        return Iterator(access_, context_, 0);
    }

    [[nodiscard]]
    auto end() -> Iterator
    {
        return Iterator(
            access_, context_, context_.storage != nullptr ? context_.storage->size() : 0
        );
    }

private:

    QueryAccess& access_;

    QueryContext context_;
};

} // namespace ECS

#endif // ECS_QUERY_QUERY_HPP
