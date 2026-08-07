#include "ECS/World.hpp"
#include "ECS/Entity.hpp"


namespace ECS
{


World::World()
    :
    storages_(signatures_),
    queryExecutor_(
        storages_,
        signatures_
    )
{
}


auto World::create()
    -> Entity
{
    return entities_.create();
}


auto World::destroy(
    Entity entity
) -> void
{
    storages_.removeEntity(entity);

    signatures_.remove(entity);

    entities_.destroy(entity);
}


}
