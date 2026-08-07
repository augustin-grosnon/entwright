#pragma once

#include "ECS/ComponentManager.hpp"
#include "ECS/EntityManager.hpp"


namespace ECS
{


class World
{
public:

    Entity createEntity();


    void destroyEntity(
        Entity entity
    );


    bool isValid(
        Entity entity
    ) const;


    ComponentManager& components();


    const ComponentManager& components() const;


private:

    EntityManager entities_;

    ComponentManager components_;
};


}
