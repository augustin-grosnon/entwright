#ifndef ECS_QUERY_QUERYBUILDER_HPP
#define ECS_QUERY_QUERYBUILDER_HPP

#include "ECS/Component/Component.hpp"
#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/Query.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Query/QueryFlag.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"

#include <optional>
#include <tuple>

namespace ECS
{

template <typename RequiredTuple, typename OptionalTuple, QueryFlag Flags = QueryFlag::None>
class QueryBuilder;

template <Component... Required, Component... Optional, QueryFlag Flags>
class QueryBuilder<std::tuple<Required...>, std::tuple<Optional...>, Flags>
{
public:

    QueryBuilder(
        QueryAccess& access, QueryCache& cache, QueryExecutor& executor
    )
        : access_(access)
        , cache_(cache)
        , executor_(executor)
    {
        (required_.set(TypeRegistry::id<Required>()), ...);
    }

    template <typename... Excluded> auto exclude() -> QueryBuilder&
    {
        (excluded_.set(TypeRegistry::id<Excluded>()), ...);

        return *this;
    }

    template <Component Component>
    [[nodiscard]]
    auto optional()
        -> QueryBuilder<std::tuple<Required...>, std::tuple<Optional..., Component>, Flags>
    {
        using Builder =
            QueryBuilder<std::tuple<Required...>, std::tuple<Optional..., Component>, Flags>;

        auto optional = optional_;

        optional.set(TypeRegistry::id<Component>());

        return Builder(
            access_,
            cache_,
            executor_,
            required_,
            excluded_,
            optional,
            layer_,
            scene_,
            relationship_,
            parent_
        );
    }

    [[nodiscard]]
    auto includeEntity() -> QueryBuilder<
        std::tuple<Required...>,
        std::tuple<Optional...>,
        Flags | QueryFlag::IncludeEntity>
    {
        using Builder = QueryBuilder<
            std::tuple<Required...>,
            std::tuple<Optional...>,
            Flags | QueryFlag::IncludeEntity>;

        return Builder(
            access_,
            cache_,
            executor_,
            required_,
            excluded_,
            optional_,
            layer_,
            scene_,
            relationship_,
            parent_
        );
    }

    auto onlyLayer(
        LayerID layer
    ) -> QueryBuilder&
    {
        layer_ = layer;

        return *this;
    }

    auto onlyScene(
        SceneHandle scene
    ) -> QueryBuilder&
    {
        scene_ = scene;

        return *this;
    }

    auto withParent() -> QueryBuilder&
    {
        relationship_ = QueryRelationshipFilter::WithParent;

        parent_.reset();

        return *this;
    }

    auto withoutParent() -> QueryBuilder&
    {
        relationship_ = QueryRelationshipFilter::WithoutParent;

        parent_.reset();

        return *this;
    }

    auto withChildren() -> QueryBuilder&
    {
        relationship_ = QueryRelationshipFilter::WithChildren;

        parent_.reset();

        return *this;
    }

    auto onlyChildOf(
        Entity parent
    ) -> QueryBuilder&
    {
        relationship_ = QueryRelationshipFilter::OnlyChildOf;

        parent_ = parent;

        return *this;
    }

    [[nodiscard]]
    auto build() -> Query<std::tuple<Required...>, std::tuple<Optional...>, Flags>
    {
        std::optional<Entity> parent;

        if (relationship_ == QueryRelationshipFilter::OnlyChildOf)
        {
            parent = parent_;
        }

        const auto& plan = cache_.get(
            QueryDefinition{
                .required = required_,
                .excluded = excluded_,
                .optional = optional_,
                .layer = layer_,
                .scene = scene_,
                .relationship = relationship_,
                .parent = parent}
        );

        return Query<std::tuple<Required...>, std::tuple<Optional...>, Flags>(
            access_, executor_.execute(plan)
        );
    }

private:

    template <typename RequiredTuple, typename OptionalTuple, QueryFlag OtherFlags>
    friend class QueryBuilder;

    QueryBuilder(
        QueryAccess& access,
        QueryCache& cache,
        QueryExecutor& executor,
        ComponentMask required,
        ComponentMask excluded,
        ComponentMask optional,
        std::optional<LayerID> layer,
        std::optional<SceneHandle> scene,
        QueryRelationshipFilter relationship,
        std::optional<Entity> parent
    )
        : access_(access)
        , cache_(cache)
        , executor_(executor)
        , required_(required)
        , excluded_(excluded)
        , optional_(optional)
        , layer_(layer)
        , scene_(scene)
        , relationship_(relationship)
        , parent_(parent)
    {
    }

    QueryAccess& access_;

    QueryCache& cache_;

    QueryExecutor& executor_;

    ComponentMask required_;

    ComponentMask excluded_;

    ComponentMask optional_;

    std::optional<LayerID> layer_;

    std::optional<SceneHandle> scene_;

    QueryRelationshipFilter relationship_ = QueryRelationshipFilter::None;

    std::optional<Entity> parent_;
};

} // namespace ECS

#endif // ECS_QUERY_QUERYBUILDER_HPP
