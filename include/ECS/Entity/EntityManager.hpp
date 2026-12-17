#ifndef ECS_ENTITY_ENTITYMANAGER_HPP
#define ECS_ENTITY_ENTITYMANAGER_HPP

#include "ECS/Core/Types.hpp"
#include "ECS/Entity/Entity.hpp"

#include <queue>
#include <vector>

namespace ECS
{

class EntityManager
{
public:

    EntityManager();

    auto create() -> Entity;

    void destroy(Entity entity);

    [[nodiscard]]
    auto isValid(Entity entity) const -> bool;

private:

    struct EntityData
    {
        Generation generation = 0;

        bool alive = false;
    };

    std::vector<EntityData> entities_;

    std::queue<EntityID> freeIDs_;
};

} // namespace ECS

#endif // ECS_ENTITY_ENTITYMANAGER_HPP
