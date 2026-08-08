#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntitySignatures.hpp"


namespace ECS
{


auto EntitySignatures::add(
    Entity entity,
    TypeID type
) -> void
{
    ensureSize(entity);

    signatures_[entity.id].set(type);
}


auto EntitySignatures::remove(
    Entity entity,
    TypeID type
) -> void
{
    if (entity.id >= signatures_.size())
    {
        return;
    }


    signatures_[entity.id].reset(type);
}


auto EntitySignatures::has(
    Entity entity,
    TypeID type
) const -> bool
{
    if (entity.id >= signatures_.size())
    {
        return false;
    }


    return signatures_[entity.id].test(type);
}


auto EntitySignatures::get(
    Entity entity
) const -> const ComponentMask&
{
    static const ComponentMask empty{};


    if (entity.id >= signatures_.size())
    {
        return empty;
    }


    return signatures_[entity.id];
}


auto EntitySignatures::remove(
    Entity entity
) -> void
{
    if (entity.id >= signatures_.size())
    {
        return;
    }


    signatures_[entity.id] = {};
}


auto EntitySignatures::ensureSize(
    Entity entity
) -> void
{
    if (entity.id >= signatures_.size())
    {
        signatures_.resize(
            entity.id + 1
        );
    }
}


}
