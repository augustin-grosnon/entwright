#include "ECS/World.hpp"
#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <memory>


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


    storages_.removeEntity(
        entity
    );


    signatures_.remove(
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
    return signatures_.get(
        entity
    );
}


auto World::getComponent(
    Entity entity,
    TypeID type
) -> void*
{
    return storages_.getRaw(
        type,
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
