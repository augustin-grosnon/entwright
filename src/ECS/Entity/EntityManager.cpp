#include "ECS/Core/Types.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntityManager.hpp"


namespace ECS
{

EntityManager::EntityManager()
{
    entities_.resize(1);
}


auto EntityManager::create() -> Entity
{
    EntityID id = 0;


    if (!freeIDs_.empty())
    {
        id = freeIDs_.front();

        freeIDs_.pop();
    }
    else
    {
        id =
            static_cast<EntityID>(
                entities_.size()
            );

        entities_.push_back({});
    }


    auto& data =
        entities_[id];


    data.alive = true;


    return
    {
        .id = id,

        .generation = data.generation
    };
}


void EntityManager::destroy(
    Entity entity
)
{
    if (!isValid(entity))
    {
        return;
    }


    auto& data =
        entities_[entity.id];


    data.alive = false;


    ++data.generation;


    freeIDs_.push(
        entity.id
    );
}


auto EntityManager::isValid(
    Entity entity
) const -> bool
{
    if (entity.id >= entities_.size())
    {
        return false;
    }


    const auto& data =
        entities_[entity.id];


    return data.alive &&
        data.generation == entity.generation;
}


}
