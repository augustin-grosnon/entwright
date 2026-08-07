#pragma once

#include "ECS/Query/QueryContext.hpp"

#include <cstddef>
#include <tuple>


namespace ECS
{


class World;


template<typename... Components>
class QueryIterator
{
public:

    using Value =
        std::tuple<
            Components&...
        >;


    QueryIterator(
        World& world,
        const QueryContext& context,
        std::size_t index
    )
        :
        world_(world),
        context_(context),
        index_(index)
    {
        skipInvalid();
    }


    auto operator++()
        -> QueryIterator&
    {
        ++index_;

        skipInvalid();

        return *this;
    }


    [[nodiscard]]
    auto operator*()
        -> Value;


    [[nodiscard]]
    auto operator==(
        const QueryIterator& other
    ) const -> bool
    {
        return index_ == other.index_;
    }


private:

    auto skipInvalid()
        -> void;


    World& world_;

    const QueryContext& context_;

    std::size_t index_;
};


}
