#pragma once

#include "ECS/Asset/AssetManager.hpp"
#include "ECS/Component/Component.hpp"
#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntityAccess.hpp"
#include "ECS/Entity/EntityLayers.hpp"
#include "ECS/Entity/EntityManager.hpp"
#include "ECS/Entity/EntitySignatures.hpp"
#include "ECS/Event/EventBus.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryBuilder.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Relationship/RelationshipManager.hpp"
#include "ECS/Resource/Resource.hpp"
#include "ECS/Resource/ResourceRegistry.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/LayerManager.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/Scene/SceneManager.hpp"
#include "ECS/Storage/StorageRegistry.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <cassert>
#include <memory>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>


namespace ECS
{


class CommandBuffer;

class Scheduler;

class SystemContext;


class World final :
    public QueryAccess,
    public EntityAccess
{
public:

    World();


    ~World() override;


    [[nodiscard]]
    auto create()
        -> Entity override;


    [[nodiscard]]
    auto isValid(
        Entity entity
    ) const -> bool;


    auto destroy(
        Entity entity
    ) -> void;


    template<Component Component>
    auto add(
        Entity entity,
        Component component
    ) -> void
    {
        if (!isValid(entity))
        {
            return;
        }


        storages_.add(
            entity,
            std::move(component)
        );
    }


    template<Component Component>
    auto replace(
        Entity entity,
        Component component
    ) -> void
    {
        if (!isValid(entity))
        {
            return;
        }


        storages_.replace(
            entity,
            std::move(component)
        );
    }


    template<Component Component>
    auto remove(
        Entity entity
    ) -> void
    {
        if (!isValid(entity))
        {
            return;
        }


        storages_.remove<Component>(
            entity
        );
    }


    template<Component Component>
    [[nodiscard]]
    auto has(
        Entity entity
    ) const -> bool
    {
        if (!isValid(entity))
        {
            return false;
        }


        return storages_.has<Component>(
            entity
        );
    }


    template<Component Component>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> Component&
    {
        assert(
            isValid(entity)
        );


        return storages_.get<Component>(
            entity
        );
    }


    template<
        Component First,
        Component... Components
    >
    [[nodiscard]]
    auto query()
        -> QueryBuilder<
            std::tuple<First, Components...>,
            std::tuple<>
        >
    {
        return QueryBuilder<
            std::tuple<First, Components...>,
            std::tuple<>
        >(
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


    [[nodiscard]]
    auto scenes()
        -> SceneManager&
    {
        return scenes_;
    }


    [[nodiscard]]
    auto scenes() const
        -> const SceneManager&
    {
        return scenes_;
    }


    [[nodiscard]]
    auto layers()
        -> LayerManager&
    {
        return layers_;
    }


    [[nodiscard]]
    auto layers() const
        -> const LayerManager&
    {
        return layers_;
    }


    auto setScene(
        Entity entity,
        SceneHandle scene
    ) -> void
    {
        if (!isValid(entity))
        {
            return;
        }


        if (!scenes_.isValid(scene))
        {
            return;
        }


        scenes_.assign(
            entity,
            scene
        );
    }


    auto removeFromScene(
        Entity entity
    ) -> void
    {
        if (!isValid(entity))
        {
            return;
        }


        scenes_.remove(
            entity
        );
    }


    [[nodiscard]]
    auto scene(
        Entity entity
    ) const
        -> std::optional<SceneHandle> override;


    auto setLayer(
        Entity entity,
        LayerID layer
    ) -> void;


    [[nodiscard]]
    auto layer(
        Entity entity
    ) const
        -> LayerID override;


    [[nodiscard]]
    auto relationships()
        -> RelationshipManager&;


    [[nodiscard]]
    auto relationships() const
        -> const RelationshipManager&;


    auto setParent(
        Entity child,
        Entity parent
    ) -> void;


    auto detach(
        Entity child
    ) -> void;


    [[nodiscard]]
    auto parent(
        Entity child
    ) const
        -> std::optional<Entity> override;


    [[nodiscard]]
    auto children(
        Entity parent
    ) const
        -> const std::vector<Entity>&;


    [[nodiscard]]
    auto hasChildren(
        Entity entity
    ) const
        -> bool override;


private:

    auto runPhase(
        SystemContext& context,
        SystemPhase phase
    ) -> void;


    EntityManager entities_;

    EntitySignatures signatures_;

    EntityLayers entityLayers_;

    StorageRegistry storages_;

    QueryCache queries_;

    QueryExecutor queryExecutor_;

    std::unique_ptr<CommandBuffer> commands_; // ? is this unique_ptr approach satisfactory? same question applies to similar fields

    std::unique_ptr<Scheduler> scheduler_;

    ResourceRegistry resources_;

    EventBus events_;

    AssetManager assets_;

    SceneManager scenes_;

    LayerManager layers_;

    RelationshipManager relationships_;
};


}
