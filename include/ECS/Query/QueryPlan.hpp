#pragma once

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryDefinition.hpp"


namespace ECS
{


class QueryPlan
{
public:

    explicit QueryPlan(
        QueryDefinition definition
    )
        :
        definition_(definition)
    {
    }


    [[nodiscard]]
    auto matches(
        const ComponentMask& signature
    ) const -> bool
    {
        return
            signature.contains(
                definition_.required
            )
            &&
            !signature.intersects(
                definition_.excluded
            );
    }


    [[nodiscard]]
    auto matches(
        QueryAccess& access,
        Entity entity,
        const ComponentMask& signature
    ) const -> bool
    {
        if (!matches(signature))
        {
            return false;
        }


        if (
            definition_.layer.has_value()
            &&
            access.layer(entity) !=
                *definition_.layer
        )
        {
            return false;
        }


        if (definition_.scene.has_value())
        {
            const auto entityScene =
                access.scene(entity);


            if (
                !entityScene.has_value()
                ||
                *entityScene !=
                    *definition_.scene
            )
            {
                return false;
            }
        }


        switch (definition_.relationship)
        {
            case QueryRelationshipFilter::None:
                return true;


            case QueryRelationshipFilter::WithParent:
                return access.parent(entity).has_value();


            case QueryRelationshipFilter::WithoutParent:
                return !access.parent(entity).has_value();


            case QueryRelationshipFilter::WithChildren:
                return access.hasChildren(entity);


            case QueryRelationshipFilter::OnlyChildOf:
            {
                if (!definition_.parent.has_value())
                {
                    return false;
                }

                const auto entityParent =
                    access.parent(entity);

                return
                    entityParent.has_value()
                    &&
                    *entityParent == *definition_.parent;
            }
        }


        return false;
    }


    [[nodiscard]]
    auto definition() const
        -> const QueryDefinition&
    {
        return definition_;
    }


private:

    QueryDefinition definition_;
};


}
