#include "ECS/System/SystemContext.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


namespace
{


struct Spawned
{
};


struct EntityCreationSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        const auto entity =
            context.createEntity();


        context.commands().add(
            entity,
            Spawned{}
        );
    }
};


TEST(
    EntityAccessTest,
    SystemCanCreateEntity
)
{
    ECS::World world;

    world.scheduler().add<
        EntityCreationSystem
    >().at(
        ECS::SystemPhase::Gameplay
    );

    world.update(
        0.0F
    );

    auto query =
        world.query<Spawned>()
            .build();

    EXPECT_NE(
        query.begin(),
        query.end()
    );
}


}
