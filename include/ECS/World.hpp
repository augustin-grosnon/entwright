#pragma once

#include "ECS/Asset/AssetManager.hpp"
#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntityManager.hpp"
#include "ECS/Entity/EntitySignatures.hpp"
#include "ECS/Event/EventBus.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryBuilder.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Resource/Resource.hpp"
#include "ECS/Resource/ResourceRegistry.hpp"
#include "ECS/Storage/StorageRegistry.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <memory>
#include <utility>


namespace ECS
{


class CommandBuffer;

class Scheduler;

class SystemContext;


class World final :
    public QueryAccess
{
public:

    World();


    ~World() override;


    [[nodiscard]]
    auto create()
        -> Entity;


    [[nodiscard]]
    auto isValid(
        Entity entity
    ) const -> bool;


    auto destroy(
        Entity entity
    ) -> void;


    template<typename Component>
    auto add(
        Entity entity,
        Component component
    ) -> void
    {
        storages_.add(
            entity,
            std::move(component)
        );
    }


    template<typename Component>
    auto remove(
        Entity entity
    ) -> void
    {
        storages_.remove<Component>(
            entity
        );
    }


    template<typename Component>
    [[nodiscard]]
    auto has(
        Entity entity
    ) const -> bool
    {
        return storages_.has<Component>(
            entity
        );
    }


    template<typename Component>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> Component&
    {
        return storages_.get<Component>(
            entity
        );
    }


    template<typename... Components>
    [[nodiscard]]
    auto query()
        -> QueryBuilder<Components...>
    {
        return QueryBuilder<Components...>(
            *this,
            queries_,
            queryExecutor_
        );
    }


    [[nodiscard]]
    auto signature(
        Entity entity
    ) const -> const ComponentMask& override;


    auto getComponent(
        Entity entity,
        TypeID type
    ) -> void* override;


    [[nodiscard]]
    auto commands()
        -> CommandBuffer&;


    [[nodiscard]]
    auto scheduler()
        -> Scheduler&;


    auto update(
        float deltaTime
    ) -> void;


    auto commit() // ! `commit` should be private, but we currently set it public for tests -> TODO: make the tests able to access these private methods
        -> void;


    template<Resource T, typename... Args>
    auto addResource(
        Args&&... args
    ) -> T&
    {
        return resources_.add<T>(
            std::forward<Args>(args)...
        );
    }


    template<Resource T>
    auto addResource(
        T resource
    ) -> T&
    {
        return resources_.add<T>(
            std::move(resource)
        );
    }


    template<Resource T>
    auto removeResource()
        -> void
    {
        resources_.remove<T>();
    }


    template<Resource T>
    [[nodiscard]]
    auto hasResource() const
        -> bool
    {
        return resources_.has<T>();
    }


    template<Resource T>
    [[nodiscard]]
    auto resource()
        -> T&
    {
        return resources_.get<T>();
    }


    template<Resource T>
    [[nodiscard]]
    auto resource() const
        -> const T&
    {
        return resources_.get<T>();
    }


    template<Resource T>
    [[nodiscard]]
    auto tryResource()
        -> T*
    {
        return resources_.tryGet<T>();
    }


    template<Resource T>
    [[nodiscard]]
    auto tryResource() const
        -> const T*
    {
        return resources_.tryGet<T>();
    }


    [[nodiscard]]
    auto assets()
        -> AssetManager&
    {
        return assets_;
    }


    [[nodiscard]]
    auto assets() const
        -> const AssetManager&
    {
        return assets_;
    }


private:


    auto runPhase(
        SystemContext& context,
        SystemPhase phase
    ) -> void;


    EntityManager entities_;

    EntitySignatures signatures_;

    StorageRegistry storages_;

    QueryCache queries_;

    QueryExecutor queryExecutor_;

    std::unique_ptr<CommandBuffer> commands_; // ? is this unique_ptr approach satisfactory? same question applies to similar fields

    std::unique_ptr<Scheduler> scheduler_;

    ResourceRegistry resources_;

    EventBus events_;

    AssetManager assets_;
};


}
