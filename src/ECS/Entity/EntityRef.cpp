#include "ECS/Entity/EntityRef.hpp"

#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/World/World.hpp"

namespace ECS
{

auto EntityRef::isValid() const -> bool
{
    return world.isValid(entity);
}

auto EntityRef::destroy() -> void
{
    world.destroy(entity);
}

auto EntityRef::setScene(
    SceneHandle scene
) -> EntityRef&
{
    world.setScene(entity, scene);

    return *this;
}

auto EntityRef::setLayer(
    LayerID layer
) -> EntityRef&
{
    world.setLayer(entity, layer);

    return *this;
}

auto EntityRef::setParent(
    Entity parent
) -> EntityRef&
{
    world.setParent(entity, parent);

    return *this;
}

} // namespace ECS
