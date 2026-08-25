#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/LayerManager.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


namespace
{


TEST(
    LayerManagerTest,
    DefaultLayerExists
)
{
    ECS::LayerManager layers;

    EXPECT_TRUE(
        layers.isValid(
            ECS::DefaultLayer
        )
    );

    EXPECT_EQ(
        layers.find("Default"),
        ECS::DefaultLayer
    );

    EXPECT_EQ(
        layers.name(ECS::DefaultLayer),
        "Default"
    );

    EXPECT_EQ(
        layers.size(),
        1
    );
}


TEST(
    LayerManagerTest,
    CreateProducesValidLayer
)
{
    ECS::LayerManager layers;

    const auto gameplay =
        layers.create(
            "Gameplay"
        );

    EXPECT_TRUE(
        layers.isValid(gameplay)
    );

    EXPECT_EQ(
        layers.find("Gameplay"),
        gameplay
    );

    EXPECT_EQ(
        layers.name(gameplay),
        "Gameplay"
    );
}


TEST(
    LayerManagerTest,
    UnknownLayerNameReturnsInvalidLayer
)
{
    ECS::LayerManager layers;

    EXPECT_EQ(
        layers.find("Unknown"),
        ECS::InvalidLayer
    );
}


TEST(
    LayerManagerTest,
    InvalidLayerIsRejected
)
{
    ECS::LayerManager layers;

    EXPECT_FALSE(
        layers.isValid(
            ECS::InvalidLayer
        )
    );
}


TEST(
    LayerManagerTest,
    WorldEntitiesUseDefaultLayer
)
{
    ECS::World world;

    const auto entity =
        world.create();

    EXPECT_EQ(
        world.layer(entity),
        ECS::DefaultLayer
    );
}


TEST(
    LayerManagerTest,
    WorldEntityCanChangeLayer
)
{
    ECS::World world;

    const auto gameplay =
        world.layers().create(
            "Gameplay"
        );

    const auto entity =
        world.create();

    world.setLayer(
        entity,
        gameplay
    );

    EXPECT_EQ(
        world.layer(entity),
        gameplay
    );
}


TEST(
    LayerManagerTest,
    InvalidWorldLayerDoesNotChangeEntityLayer
)
{
    ECS::World world;

    const auto entity =
        world.create();

    world.setLayer(
        entity,
        ECS::InvalidLayer
    );

    EXPECT_EQ(
        world.layer(entity),
        ECS::DefaultLayer
    );
}


TEST(
    LayerManagerTest,
    LayerNamesMustBeUnique
)
{
    ECS::LayerManager layers;

    const auto _ =
        layers.create(
            "Gameplay"
        );

    EXPECT_DEATH(
        const auto _ =
            layers.create(
                "Gameplay"
            ),
        "Layer name is already registered"
    );
}


TEST(
    LayerManagerTest,
    EmptyLayerNameIsRejected
)
{
    ECS::LayerManager layers;

    EXPECT_DEATH(
        const auto _ =
            layers.create(
                ""
            ),
        "Layer name cannot be empty"
    );
}


TEST(
    LayerManagerTest,
    InvalidWorldEntityCannotChangeLayer
)
{
    ECS::World world;

    const auto gameplay =
        world.layers().create(
            "Gameplay"
        );

    const auto entity =
        world.create();

    world.destroy(
        entity
    );

    world.setLayer(
        entity,
        gameplay
    );

    EXPECT_FALSE(
        world.isValid(entity)
    );
}


}
