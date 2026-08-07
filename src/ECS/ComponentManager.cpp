#include "ECS/ComponentManager.hpp"
#include "ECS/Entity.hpp"
#include "ECS/EntitySignatures.hpp"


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


}
