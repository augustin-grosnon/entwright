#pragma once

#include "ECS/Query/QueryPlan.hpp"


namespace ECS
{


class World;


template<typename... Components>
class Query
{
public:

    Query(
        World& world,
        QueryPlan& plan
    )
        :
        world_(world),
        plan_(plan)
    {
    }


    [[nodiscard]]
    auto begin();


    [[nodiscard]]
    auto end();


private:

    World& world_;

    QueryPlan& plan_;
};


}
