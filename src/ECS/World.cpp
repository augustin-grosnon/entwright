#include "ECS/World.hpp"


namespace ECS
{


Entity World::createEntity()
{
    return entities_.create();
}


void World::destroyEntity(
    Entity entity
)
{
    if (!entities_.isValid(entity))
    {
        return;
    }


    components_.remove(entity); // TODO: update after type-erased storage implementation


    entities_.destroy(entity);
}


bool World::isValid(
    Entity entity
) const
{
    return entities_.isValid(entity);
}


ComponentManager& World::components()
{
    return components_;
}


const ComponentManager& World::components() const
{
    return components_;
}


}
