#include "ECS/Entity/EntityRef.hpp"

#include "ECS/World/World.hpp"

#include <gtest/gtest.h>

namespace
{

struct Health
{
    int value;
};

struct Armor
{
    int value;
};

TEST(
    EntityRefTest, AddsReplacesAndRemovesComponents
)
{
    ECS::World world;

    auto entity = world.getEntityRef(world.create());

    entity.add(Health{.value = 100}).add(Armor{.value = 5});

    EXPECT_EQ(entity.get<Health>().value, 100);

    EXPECT_TRUE(entity.has<Armor>());

    entity.replace(Health{.value = 50}).remove<Armor>();

    EXPECT_EQ(world.get<Health>(entity.entity).value, 50);

    EXPECT_FALSE(world.has<Armor>(entity.entity));
}

TEST(
    EntityRefTest, SetsSceneLayerAndParent
)
{
    ECS::World world;

    const auto scene = world.scenes().create();

    const auto layer = world.layers().create("Units");

    const auto parent = world.create();

    auto entity = world.getEntityRef(world.create());

    entity.setScene(scene).setLayer(layer).setParent(parent);

    EXPECT_EQ(world.scene(entity.entity), scene);

    EXPECT_EQ(world.layer(entity.entity), layer);

    EXPECT_EQ(world.parent(entity.entity), parent);
}

TEST(
    EntityRefTest, BecomesInvalidOnceDestroyed
)
{
    ECS::World world;

    auto entity = world.getEntityRef(world.create());

    EXPECT_TRUE(entity.isValid());

    entity.destroy();

    EXPECT_FALSE(entity.isValid());

    entity.add(Health{.value = 100});

    EXPECT_FALSE(entity.has<Health>());
}

} // namespace
