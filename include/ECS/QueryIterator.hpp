#pragma once

#include <cstddef>
#include <tuple>


namespace ECS
{


template<typename... Components>
class Query;


template<typename... Components>
class QueryIterator
{
public:

    using Value =
        std::tuple<Components&...>;


    auto operator*() const -> Value;


    auto operator++()
        -> QueryIterator&;


    auto operator!=(
        const QueryIterator& other
    ) const -> bool;


private:

    friend class Query<Components...>;


    QueryIterator(
        Query<Components...>* query,
        std::size_t index
    )
        :
        query_(query),
        index_(index)
    {
    }


    Query<Components...>* query_;

    std::size_t index_;
};


}
