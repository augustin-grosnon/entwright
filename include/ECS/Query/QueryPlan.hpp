#pragma once

#include "ECS/Core/ComponentMask.hpp"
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
        return signature.contains(
                   definition_.required
               )
            &&
               !signature.intersects(
                   definition_.excluded
               );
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
