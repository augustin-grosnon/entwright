#pragma once

#include "ECS/Entity.hpp"

#include <queue>
#include <vector>


namespace ECS
{


class EntityManager
{
public:

    Entity create();


    void destroy(
        Entity entity
    );


    bool isValid(
        Entity entity
    ) const;


private:

    struct EntityData
    {
        Generation generation = 0;

        bool alive = false;
    };


    std::vector<EntityData> entities_;


    std::queue<EntityID> freeIDs_;
};


}
