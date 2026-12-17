#ifndef ECS_QUERY_QUERYACCESS_HPP
#define ECS_QUERY_QUERYACCESS_HPP

#include "ECS/Component/Component.hpp"
#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"

#include <optional>

namespace ECS
{

class QueryAccess
{
public:

    QueryAccess() = default;

    QueryAccess(const QueryAccess&) = delete;

    QueryAccess(QueryAccess&&) = delete;

    auto operator=(const QueryAccess&) -> QueryAccess& = delete;

    auto operator=(QueryAccess&&) -> QueryAccess& = delete;

    virtual ~QueryAccess() = default;

    [[nodiscard]]
    virtual auto signature(Entity entity) const -> const ComponentMask& = 0;

    virtual auto getComponent(Entity entity, TypeID type) -> void* = 0;

    [[nodiscard]]
    virtual auto scene(Entity entity) const -> std::optional<SceneHandle> = 0;

    [[nodiscard]]
    virtual auto layer(Entity entity) const -> LayerID = 0;

    [[nodiscard]]
    virtual auto parent(Entity entity) const -> std::optional<Entity> = 0;

    [[nodiscard]]
    virtual auto hasChildren(Entity entity) const -> bool = 0;

    template <Component Component>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> Component&
    {
        return *static_cast<Component*>(getComponent(entity, TypeRegistry::id<Component>()));
    }
};

} // namespace ECS

#endif // ECS_QUERY_QUERYACCESS_HPP
