#include "ECS/World/World.hpp"

#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Relationship/RelationshipManager.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <memory>
#include <optional>
#include <vector>


namespace ECS
{


World::World()
    :
    signatures_(),
    storages_(
        signatures_
    ),
    queries_(),
    queryExecutor_(
        storages_,
        signatures_
    ),
    commands_(
        std::make_unique<
            CommandBuffer
        >()
    ),
    scheduler_(
        std::make_unique<
            Scheduler
        >()
    )
{
}


World::~World() = default;


auto World::create()
    -> Entity
{
    return entities_.create();
}


auto World::destroy(
    Entity entity
) -> void
{
    if (!entities_.isValid(entity))
    {
        return;
    }


    relationships_.remove(
        entity
    );


    scenes_.remove(
        entity
    );


    entityLayers_.remove(
        entity
    );


    storages_.removeEntity(
        entity
    );


    entities_.destroy(
        entity
    );
}


[[nodiscard]]
auto World::isValid(
    Entity entity
) const -> bool
{
    return entities_.isValid(
        entity
    );
}


[[nodiscard]]
auto World::signature(
    Entity entity
) const -> const ComponentMask&
{
    static const ComponentMask empty{};


    if (!isValid(entity))
    {
        return empty;
    }


    return signatures_.get(
        entity
    );
}


auto World::getComponent(
    Entity entity,
    TypeID type
) -> void*
{
    if (!isValid(entity))
    {
        return nullptr;
    }


    return storages_.getRaw(
        type,
        entity
    );
}


[[nodiscard]]
auto World::scene(
    Entity entity
) const
    -> std::optional<SceneHandle>
{
    if (!isValid(entity))
    {
        return std::nullopt;
    }


    return scenes_.scene(
        entity
    );
}


auto World::setLayer(
    Entity entity,
    LayerID layer
) -> void
{
    if (!isValid(entity))
    {
        return;
    }


    if (!layers_.isValid(layer))
    {
        return;
    }


    entityLayers_.set(
        entity,
        layer
    );
}


[[nodiscard]]
auto World::layer(
    Entity entity
) const
    -> LayerID
{
    if (!isValid(entity))
    {
        return DefaultLayer;
    }


    return entityLayers_.get(
        entity
    );
}


[[nodiscard]]
auto World::relationships()
    -> RelationshipManager&
{
    return relationships_;
}


[[nodiscard]]
auto World::relationships() const
    -> const RelationshipManager&
{
    return relationships_;
}


auto World::setParent(
    Entity child,
    Entity parent
) -> void
{
    if (!isValid(child))
    {
        return;
    }


    if (!isValid(parent))
    {
        return;
    }


    if (child == parent)
    {
        return;
    }


    relationships_.setParent(
        child,
        parent
    );
}


auto World::detach(
    Entity child
) -> void
{
    if (!isValid(child))
    {
        return;
    }


    relationships_.detach(
        child
    );
}


[[nodiscard]]
auto World::parent(
    Entity child
) const
    -> std::optional<Entity>
{
    return relationships_.parent(
        child
    );
}


[[nodiscard]]
auto World::children(
    Entity parent
) const
    -> const std::vector<Entity>&
{
    return relationships_.children(
        parent
    );
}


[[nodiscard]]
auto World::hasChildren(
    Entity entity
) const
    -> bool
{
    return relationships_.hasChildren(
        entity
    );
}


[[nodiscard]]
auto World::commands()
    -> CommandBuffer&
{
    return *commands_;
}


[[nodiscard]]
auto World::scheduler()
    -> Scheduler&
{
    return *scheduler_;
}


auto World::update(
    float deltaTime
) -> void
{
    SystemContext context(
        *this,
        *this,
        queries_,
        queryExecutor_,
        *commands_,
        resources_,
        events_,
        assets_,
        deltaTime
    );


    runPhase(
        context,
        SystemPhase::Input
    );

    runPhase(
        context,
        SystemPhase::Simulation
    );

    runPhase(
        context,
        SystemPhase::Gameplay
    );

    runPhase(
        context,
        SystemPhase::Presentation
    );

    runPhase(
        context,
        SystemPhase::Cleanup
    );

    events_.clear();
}


auto World::commit()
    -> void
{
    commands_->execute(
        *this
    );
}


auto World::runPhase(
    SystemContext& context,
    SystemPhase phase
) -> void
{
    scheduler_->run(
        context,
        phase
    );

    commit();
}


}
