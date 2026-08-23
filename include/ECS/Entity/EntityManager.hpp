#pragma once

#include "ECS/Core/Types.hpp"
#include "ECS/Entity/Entity.hpp"

#include <queue>
#include <vector>


namespace ECS
{


class EntityManager
{
public:

    EntityManager();


    auto create() -> Entity;


    void destroy(
        Entity entity
    );


    [[nodiscard]]
    auto isValid(
        Entity entity
    ) const -> bool;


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
