#ifndef ECS_ENTITY_ENTITYACCESS_HPP
#define ECS_ENTITY_ENTITYACCESS_HPP

#include "ECS/Entity/Entity.hpp"

namespace ECS
{

class EntityAccess
{
public:

    EntityAccess() = default;

    EntityAccess(const EntityAccess&) = delete;

    EntityAccess(EntityAccess&&) = delete;

    auto operator=(const EntityAccess&) -> EntityAccess& = delete;

    auto operator=(EntityAccess&&) -> EntityAccess& = delete;

    virtual ~EntityAccess() = default;

    [[nodiscard]]
    virtual auto create() -> Entity = 0;

    [[nodiscard]]
    virtual auto isValid(Entity entity) const -> bool = 0;
};

} // namespace ECS

#endif // ECS_ENTITY_ENTITYACCESS_HPP
