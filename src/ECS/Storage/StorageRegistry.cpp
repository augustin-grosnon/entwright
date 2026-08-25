#include "ECS/Storage/StorageRegistry.hpp"

#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"


namespace ECS
{


auto StorageRegistry::removeEntity(
    Entity entity
) -> void
{
    for (auto& [type, storage] :
         storages_)
    {
        storage->remove(
            entity
        );
    }


    signatures_.remove(
        entity
    );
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
        storages_.find(
            type
        );


    if (iterator == storages_.end())
    {
        return nullptr;
    }


    return iterator->second->getRaw(
        entity
    );
}


}
