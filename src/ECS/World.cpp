#include "ECS/World.hpp"
#include "ECS/ComponentManager.hpp"
#include "ECS/Entity.hpp"


namespace ECS
{


World::World()
    :
    components_(signatures_)
{
}


auto World::createEntity() -> Entity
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


    components_.removeEntity(entity);


    entities_.destroy(entity);
}


auto World::isValid(
    Entity entity
) const -> bool
{
    return entities_.isValid(entity);
}


auto World::components() -> ComponentManager&
{
    return components_;
}


auto World::components() const -> const ComponentManager&
{
    return components_;
}


}
