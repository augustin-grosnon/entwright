#include "ECS/Storage/StorageRegistry.hpp"
#include "ECS/Entity.hpp"


namespace ECS
{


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


}
