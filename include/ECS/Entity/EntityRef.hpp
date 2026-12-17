#ifndef ECS_ENTITY_ENTITYREF_HPP
#define ECS_ENTITY_ENTITYREF_HPP

#include "ECS/Component/Component.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/World/World.hpp"

#include <utility>

namespace ECS
{

/*
    Changes apply immediately, so they must not happen while a query is iterated.
    Use the CommandBuffer there.
*/
struct EntityRef
{
    Entity entity;

    World& world;

    [[nodiscard]]
    auto isValid() const -> bool;

    auto destroy() -> void;

    template <Component Component>
    auto add(
        Component component
    ) -> EntityRef&
    {
        world.add(entity, std::move(component));

        return *this;
    }

    template <Component Component>
    auto replace(
        Component component
    ) -> EntityRef&
    {
        world.replace(entity, std::move(component));

        return *this;
    }

    template <Component Component> auto remove() -> EntityRef&
    {
        world.remove<Component>(entity);

        return *this;
    }

    template <Component Component>
    [[nodiscard]]
    auto has() const -> bool
    {
        return world.has<Component>(entity);
    }

    template <Component Component>
    [[nodiscard]]
    auto get() const -> Component&
    {
        return world.get<Component>(entity);
    }

    auto setScene(SceneHandle scene) -> EntityRef&;

    auto setLayer(LayerID layer) -> EntityRef&;

    auto setParent(Entity parent) -> EntityRef&;
};

} // namespace ECS

#endif // ECS_ENTITY_ENTITYREF_HPP
