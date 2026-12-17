#ifndef ECS_QUERY_QUERYITERATOR_HPP
#define ECS_QUERY_QUERYITERATOR_HPP

#include "ECS/Component/Component.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryContext.hpp"
#include "ECS/Query/QueryFlag.hpp"

#include <cstddef>
#include <tuple>
#include <type_traits>

namespace ECS
{

template <typename RequiredTuple, typename OptionalTuple, QueryFlag Flags> class QueryIterator;

template <Component... Required, Component... Optional, QueryFlag Flags>
class QueryIterator<std::tuple<Required...>, std::tuple<Optional...>, Flags>
{
public:

    static constexpr bool includesEntity = hasFlag(Flags, QueryFlag::IncludeEntity);

    using Value = std::conditional_t<
        includesEntity,
        std::tuple<Entity, Required&..., Optional*...>,
        std::tuple<Required&..., Optional*...>>;

    using value_type = Value;

    using difference_type = std::ptrdiff_t;

    QueryIterator() = default;

    QueryIterator(
        QueryAccess& access, const QueryContext& context, std::size_t index
    )
        : access_(&access)
        , context_(&context)
        , index_(index)
    {
        skipInvalid();
    }

    auto operator++() -> QueryIterator&
    {
        ++index_;

        skipInvalid();

        return *this;
    }

    auto operator++(
        int
    ) -> void
    {
        ++*this;
    }

    [[nodiscard]]
    auto operator*() const -> Value
    {
        const auto entity = context_->storage->entities()[index_];

        if constexpr (includesEntity)
        {
            return {entity, access_->get<Required>(entity)..., getOptional<Optional>(entity)...};
        }
        else
        {
            return {access_->get<Required>(entity)..., getOptional<Optional>(entity)...};
        }
    }

    [[nodiscard]]
    auto operator==(
        const QueryIterator& other
    ) const -> bool
    {
        return index_ == other.index_ && context_ == other.context_;
    }

private:

    template <Component Component>
    [[nodiscard]]
    auto getOptional(
        Entity entity
    ) const -> Component*
    {
        if (!access_->signature(entity).test(TypeRegistry::id<Component>()))
        {
            return nullptr;
        }

        return &access_->get<Component>(entity);
    }

    auto skipInvalid() -> void
    {
        if (context_->storage == nullptr || context_->plan == nullptr)
        {
            return;
        }

        const auto& entities = context_->storage->entities();

        while (index_ < entities.size())
        {
            const auto entity = entities[index_];

            if (context_->plan->matches(*access_, entity, access_->signature(entity)))
            {
                return;
            }

            ++index_;
        }
    }

    QueryAccess* access_ = nullptr;

    const QueryContext* context_ = nullptr;

    std::size_t index_ = 0;
};

} // namespace ECS

#endif // ECS_QUERY_QUERYITERATOR_HPP
