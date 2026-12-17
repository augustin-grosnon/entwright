#ifndef ECS_SYSTEM_SYSTEMCONTEXT_HPP
#define ECS_SYSTEM_SYSTEMCONTEXT_HPP

#include "ECS/Asset/Asset.hpp"
#include "ECS/Asset/AssetHandle.hpp"
#include "ECS/Asset/AssetManager.hpp"
#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Component/Component.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntityAccess.hpp"
#include "ECS/Event/EventBus.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryBuilder.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Resource/Resource.hpp"
#include "ECS/Resource/ResourceRegistry.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <tuple>

namespace ECS
{

class Scheduler;

class SystemContext
{
public:

    SystemContext(
        QueryAccess& queryAccess,
        EntityAccess& entityAccess,
        QueryCache& queries,
        QueryExecutor& executor,
        CommandBuffer& commands,
        ResourceRegistry& resources,
        EventBus& events,
        AssetManager& assets,
        float deltaTime
    )
        : queryAccess_(queryAccess)
        , entityAccess_(entityAccess)
        , queries_(queries)
        , executor_(executor)
        , commands_(commands)
        , resources_(resources)
        , events_(events)
        , assets_(assets)
        , deltaTime_(deltaTime)
    {
    }

    [[nodiscard]]
    auto createEntity() -> Entity
    {
        return entityAccess_.create();
    }

    [[nodiscard]]
    auto isValid(
        Entity entity
    ) const -> bool
    {
        return entityAccess_.isValid(entity);
    }

    template <Component Component>
    [[nodiscard]]
    auto tryGet(
        Entity entity
    ) -> Component*
    {
        return static_cast<Component*>(
            queryAccess_.getComponent(entity, TypeRegistry::id<Component>())
        );
    }

    template <Component First, Component... Components>
    [[nodiscard]]
    auto query() -> QueryBuilder<std::tuple<First, Components...>, std::tuple<>>
    {
        return QueryBuilder<std::tuple<First, Components...>, std::tuple<>>(
            queryAccess_, queries_, executor_
        );
    }

    [[nodiscard]]
    auto commands() -> CommandBuffer&
    {
        return commands_;
    }

    [[nodiscard]]
    auto phase() const -> SystemPhase
    {
        return phase_;
    }

    [[nodiscard]]
    auto deltaTime() const -> float
    {
        return deltaTime_;
    }

    template <Resource T>
    [[nodiscard]]
    auto resource() -> T&
    {
        return resources_.get<T>();
    }

    template <Resource T>
    [[nodiscard]]
    auto resource() const -> const T&
    {
        return resources_.get<T>();
    }

    template <Resource T>
    [[nodiscard]]
    auto tryResource() -> T*
    {
        return resources_.tryGet<T>();
    }

    template <Resource T>
    [[nodiscard]]
    auto tryResource() const -> const T*
    {
        return resources_.tryGet<T>();
    }

    [[nodiscard]]
    auto events() -> EventBus&
    {
        return events_;
    }

    template <Asset T>
    [[nodiscard]]
    auto asset(
        AssetHandle<T> handle
    ) -> T&
    {
        return assets_.get(handle);
    }

    template <Asset T>
    [[nodiscard]]
    auto asset(
        AssetHandle<T> handle
    ) const -> const T&
    {
        return assets_.get(handle);
    }

    template <Asset T>
    [[nodiscard]]
    auto tryAsset(
        AssetHandle<T> handle
    ) -> T*
    {
        return assets_.tryGet(handle);
    }

    template <Asset T>
    [[nodiscard]]
    auto tryAsset(
        AssetHandle<T> handle
    ) const -> const T*
    {
        return assets_.tryGet(handle);
    }

private:

    friend class Scheduler;

    auto setPhase(
        SystemPhase phase
    ) -> void
    {
        phase_ = phase;
    }

    QueryAccess& queryAccess_;

    EntityAccess& entityAccess_;

    QueryCache& queries_;

    QueryExecutor& executor_;

    CommandBuffer& commands_;

    ResourceRegistry& resources_;

    EventBus& events_;

    AssetManager& assets_;

    SystemPhase phase_{SystemPhase::Input};

    float deltaTime_;
};

} // namespace ECS

#endif // ECS_SYSTEM_SYSTEMCONTEXT_HPP
