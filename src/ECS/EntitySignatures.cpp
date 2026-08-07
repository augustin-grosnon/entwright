#include "ECS/EntitySignatures.hpp"
#include "Core/Types.hpp"
#include "ECS/Entity.hpp"
#include "ECS/Signature.hpp"


namespace ECS
{


void EntitySignatures::addComponent(
    Entity entity,
    ComponentID component
)
{
    ensureSize(entity);


    signatures_[entity.id]
        .set(component);
}


void EntitySignatures::removeComponent(
    Entity entity,
    ComponentID component
)
{
    if (entity.id >= signatures_.size())
    {
        return;
    }


    signatures_[entity.id]
        .reset(component);
}


auto EntitySignatures::get(
    Entity entity
) const -> const ComponentMask&
{
    static const ComponentMask empty;


    if (entity.id >= signatures_.size())
    {
        return empty;
    }


    return signatures_[entity.id];
}


void EntitySignatures::remove(
    Entity entity
)
{
    if (entity.id < signatures_.size())
    {
        signatures_[entity.id].reset();
    }
}


void EntitySignatures::ensureSize(
    Entity entity
)
{
    if (entity.id >= signatures_.size())
    {
        signatures_.resize(
            entity.id + 1
        );
    }
}


}
