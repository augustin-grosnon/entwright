#include "ECS/World.hpp"
#include "ECS/Core/Signature.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"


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


auto World::signature(
    Entity entity
) const -> const ComponentMask&
{
    return signatures_.get(entity);
}


auto World::getComponent(
    Entity entity,
    TypeID type
) -> void*
{
    return storages_.getRaw(
        type,
        entity
    );
}


}
