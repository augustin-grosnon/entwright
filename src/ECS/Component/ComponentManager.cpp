#include "ECS/Component/ComponentManager.hpp"
#include "Core/Types.hpp"
#include "ECS/Core/EntitySignatures.hpp"
#include "ECS/Entity.hpp"
#include "ECS/Storage/IStorage.hpp"


namespace ECS
{


ComponentManager::ComponentManager(
    EntitySignatures& signatures
)
    :
    signatures_(signatures)
{
}


void ComponentManager::removeEntity(
    Entity entity
)
{
    for (auto& [id, storage] :
        storages_)
    {
        storage->remove(entity);
    }


    signatures_.remove(entity);
}


auto ComponentManager::getStorageBase(
    ComponentID id
) -> IStorage*
{
    auto iterator =
        storages_.find(id);


    if (iterator == storages_.end())
    {
        return nullptr;
    }


    return iterator->second.get();
}


auto ComponentManager::getStorageBase(
    ComponentID id
) const -> const IStorage*
{
    auto iterator =
        storages_.find(id);


    if (iterator == storages_.end())
    {
        return nullptr;
    }


    return iterator->second.get();
}


}
