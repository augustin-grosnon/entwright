#include "ECS/Storage/StorageRegistry.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"


namespace ECS
{


auto StorageRegistry::addRaw(
    Entity entity,
    TypeID type,
    void* component
) -> void
{
    const auto iterator =
        storages_.find(type);


    if (iterator == storages_.end())
    {
        return;
    }


    iterator->second->addRaw(
        entity,
        component
    );


    signatures_.add(
        entity,
        type
    );
}


auto StorageRegistry::remove(
    Entity entity,
    TypeID type
) -> void
{
    const auto iterator =
        storages_.find(type);


    if (iterator == storages_.end())
    {
        return;
    }


    iterator->second->remove(entity);


    signatures_.remove(
        entity,
        type
    );
}


auto StorageRegistry::removeEntity(
    Entity entity
) -> void
{
    for (auto& [type, storage] : storages_)
    {
        storage->remove(entity);
    }
}


auto StorageRegistry::storages() const
    -> const StorageMap&
{
    return storages_;
}


auto StorageRegistry::getRaw(
    TypeID type,
    Entity entity
)
    -> void*
{
    const auto iterator =
        storages_.find(type);


    if (iterator == storages_.end())
    {
        return nullptr;
    }


    return iterator->second->getRaw(entity);
}


}
