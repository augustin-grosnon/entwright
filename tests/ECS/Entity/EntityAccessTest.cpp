#include "ECS/Entity/Entity.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>

namespace
{

struct Spawned
{
};

struct Health
{
    int value = 0;
};

struct Lookup
{
    bool valid = false;

    Health* health = nullptr;
};

struct LookupSystem
{
    ECS::Entity target;

    Lookup result;

    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        result.valid = context.isValid(target);

        result.health = context.tryGet<Health>(target);
    }
};

auto lookup(
    ECS::World& world, ECS::Entity target
) -> Lookup
{
    world.scheduler().add(LookupSystem{.target = target, .result = {}});

    world.update(0.0F);

    return world.scheduler().get<LookupSystem>()->result;
}

struct EntityCreationSystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        const auto entity = context.createEntity();

        context.commands().add(entity, Spawned{});
    }
};

TEST(
    EntityAccessTest, SystemCanCreateEntity
)
{
    ECS::World world;

    world.scheduler().add<EntityCreationSystem>().at(ECS::SystemPhase::Gameplay);

    world.update(0.0F);

    auto query = world.query<Spawned>().build();

    EXPECT_NE(query.begin(), query.end());
}

TEST(
    EntityAccessTest, SystemFindsComponentOfEntity
)
{
    ECS::World world;

    const auto entity = world.create();

    world.add(entity, Health{.value = 100});

    const auto [valid, health] = lookup(world, entity);

    EXPECT_TRUE(valid);

    EXPECT_EQ(health, &world.get<Health>(entity));
}

TEST(
    EntityAccessTest, SystemGetsNullForMissingComponent
)
{
    ECS::World world;

    const auto [valid, health] = lookup(world, world.create());

    EXPECT_TRUE(valid);

    EXPECT_EQ(health, nullptr);
}

TEST(
    EntityAccessTest, SystemGetsNullForDestroyedEntity
)
{
    ECS::World world;

    const auto entity = world.create();

    world.add(entity, Health{.value = 100});

    world.destroy(entity);

    const auto [valid, health] = lookup(world, entity);

    EXPECT_FALSE(valid);

    EXPECT_EQ(health, nullptr);
}

} // namespace
