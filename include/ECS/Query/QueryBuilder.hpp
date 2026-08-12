#pragma once

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/Query.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include <optional>


namespace ECS
{


template<typename... Components>
class QueryBuilder
{
public:

    QueryBuilder(
        QueryAccess& access,
        QueryCache& cache,
        QueryExecutor& executor
    )
        :
        access_(access),
        cache_(cache),
        executor_(executor)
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


    auto withParent()
        -> QueryBuilder&
    {
        relationship_ =
            QueryRelationshipFilter::WithParent;

        parent_.reset();

        return *this;
    }


    auto withoutParent()
        -> QueryBuilder&
    {
        relationship_ =
            QueryRelationshipFilter::WithoutParent;

        parent_.reset();

        return *this;
    }


    auto withChildren()
        -> QueryBuilder&
    {
        relationship_ =
            QueryRelationshipFilter::WithChildren;

        parent_.reset();

        return *this;
    }


    auto onlyChildOf(
        Entity parent
    ) -> QueryBuilder&
    {
        relationship_ =
            QueryRelationshipFilter::OnlyChildOf;

        parent_ = parent;

        return *this;
    }


    [[nodiscard]]
    auto build()
        -> Query<Components...>
    {
        const auto& plan =
            cache_.get(
                QueryDefinition{
                    .required = required_,
                    .excluded = excluded_,
                    .layer = layer_,
                    .scene = scene_,
                    .relationship = relationship_,
                    .parent = parent_
                }
            );


        return Query<Components...>(
            access_,
            executor_.execute(plan)
        );
    }


private:

    QueryAccess& access_;

    QueryCache& cache_;

    QueryExecutor& executor_;


    ComponentMask required_;

    ComponentMask excluded_;

    std::optional<LayerID> layer_;

    std::optional<SceneHandle> scene_;

    QueryRelationshipFilter relationship_ =
        QueryRelationshipFilter::None;

    std::optional<Entity> parent_;
};


}
