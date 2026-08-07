#include "ECS/ComponentManager.hpp"


namespace ECS
{


void ComponentManager::removeEntity(
    Entity entity
)
{
    for (auto& [id, storage] :
        storages_)
    {
        storage->remove(entity);
    }
}


}
