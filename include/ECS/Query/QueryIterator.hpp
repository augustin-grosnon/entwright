#pragma once

#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryContext.hpp"

#include <cstddef>
#include <tuple>


namespace ECS
{


template<typename... Components>
class QueryIterator
{
public:

    using Value =
        std::tuple<
            Components&...
        >;


    QueryIterator(
        QueryAccess& access,
        const QueryContext& context,
        std::size_t index
    )
        :
        access_(access),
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
        -> Value
    {
        const auto entity =
            context_.storage->entities()[index_];


        return {
            access_.get<Components>(entity)...
        };
    }


    [[nodiscard]]
    auto operator==(
        const QueryIterator& other
    ) const -> bool
    {
        return
            index_ == other.index_
            &&
            context_.storage == other.context_.storage;
    }


private:

    auto skipInvalid()
        -> void
    {
        if (
            context_.storage == nullptr
            ||
            context_.plan == nullptr
        )
        {
            return;
        }


        const auto& entities =
            context_.storage->entities();


        while (index_ < entities.size())
        {
            const auto entity =
                entities[index_];


            if (
                context_.plan->matches(
                    access_,
                    entity,
                    access_.signature(entity)
                )
            )
            {
                return;
            }


            ++index_;
        }
    }


    QueryAccess& access_;

    const QueryContext& context_;

    std::size_t index_;
};


}
