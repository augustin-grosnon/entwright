#include "ECS/World.hpp"
#include "ECS/Command/CommandBuffer.hpp"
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


auto World::addRaw(
    Entity entity,
    TypeID type,
    void* component
) -> void
{
    storages_.addRaw(
        entity,
        type,
        component
    );
}


auto World::remove(
    Entity entity,
    TypeID type
) -> void
{
    storages_.remove(
        entity,
        type
    );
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


auto World::commands()
    -> CommandBuffer&
{
    return commands_;
}


auto World::commit()
    -> void
{
    commands_.execute(*this);
}


}
