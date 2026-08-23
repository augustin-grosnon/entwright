#include "ECS/Resource/ResourceRegistry.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>


namespace
{


struct Settings
{
    int width = 0;

    int height = 0;

    bool fullscreen = false;
};


struct Counter
{
    explicit Counter(
        int initial
    )
        :
        value(initial)
    {
    }


    int value;
};


struct SystemResource
{
    int value = 0;
};


struct ResourceAccessSystem
{
    explicit ResourceAccessSystem(
        int* observed
    )
        :
        observed_(observed)
    {
    }


    void operator()(
        ECS::SystemContext& context
    ) const
    {
        auto& resource =
            context.resource<SystemResource>();


        ++resource.value;


        *observed_ =
            resource.value;
    }


    int* observed_;
};


}


TEST(
    ResourceRegistryTest,
    AddResourceWithObject
)
{
    ECS::ResourceRegistry registry;


    auto& settings =
        registry.add<Settings>(
            Settings{
                .width = 1920,
                .height = 1080,
                .fullscreen = true
            }
        );


    EXPECT_EQ(
        settings.width,
        1920
    );

    EXPECT_EQ(
        settings.height,
        1080
    );

    EXPECT_TRUE(
        settings.fullscreen
    );
}


TEST(
    ResourceRegistryTest,
    AddResourceWithConstructorArguments
)
{
    ECS::ResourceRegistry registry;


    auto& counter =
        registry.add<Counter>(
            42
        );


    EXPECT_EQ(
        counter.value,
        42
    );
}


TEST(
    ResourceRegistryTest,
    HasResource
)
{
    ECS::ResourceRegistry registry;


    EXPECT_FALSE(
        registry.has<Settings>()
    );


    registry.add<Settings>(
        Settings{}
    );


    EXPECT_TRUE(
        registry.has<Settings>()
    );
}


TEST(
    ResourceRegistryTest,
    GetResource
)
{
    ECS::ResourceRegistry registry;


    registry.add<Settings>(
        Settings{
            .width = 1280,
            .height = 720
        }
    );


    auto& settings =
        registry.get<Settings>();


    EXPECT_EQ(
        settings.width,
        1280
    );

    EXPECT_EQ(
        settings.height,
        720
    );


    settings.width = 2560;


    EXPECT_EQ(
        registry.get<Settings>().width,
        2560
    );
}


TEST(
    ResourceRegistryTest,
    ConstGetResource
)
{
    const ECS::ResourceRegistry registry = [] -> ECS::ResourceRegistry {
        ECS::ResourceRegistry result;


        result.add<Settings>(
            Settings{
                .width = 1920,
                .height = 1080
            }
        );


        return result;
    }();


    const auto& settings =
        registry.get<Settings>();


    EXPECT_EQ(
        settings.width,
        1920
    );

    EXPECT_EQ(
        settings.height,
        1080
    );
}


TEST(
    ResourceRegistryTest,
    TryGetExistingResource
)
{
    ECS::ResourceRegistry registry;


    registry.add<Settings>(
        Settings{
            .width = 800,
            .height = 600
        }
    );


    auto* settings =
        registry.tryGet<Settings>();


    ASSERT_NE(
        settings,
        nullptr
    );


    EXPECT_EQ(
        settings->width,
        800
    );

    EXPECT_EQ(
        settings->height,
        600
    );
}


TEST(
    ResourceRegistryTest,
    TryGetMissingResource
)
{
    ECS::ResourceRegistry registry;


    EXPECT_EQ(
        registry.tryGet<Settings>(),
        nullptr
    );
}


TEST(
    ResourceRegistryTest,
    RemoveResource
)
{
    ECS::ResourceRegistry registry;


    registry.add<Settings>(
        Settings{}
    );


    ASSERT_TRUE(
        registry.has<Settings>()
    );


    registry.remove<Settings>();


    EXPECT_FALSE(
        registry.has<Settings>()
    );

    EXPECT_EQ(
        registry.tryGet<Settings>(),
        nullptr
    );
}


TEST(
    ResourceRegistryTest,
    SizeTracksResources
)
{
    ECS::ResourceRegistry registry;


    EXPECT_EQ(
        registry.size(),
        0
    );


    registry.add<Settings>(
        Settings{}
    );


    EXPECT_EQ(
        registry.size(),
        1
    );


    registry.add<Counter>(
        10
    );


    EXPECT_EQ(
        registry.size(),
        2
    );


    registry.remove<Settings>();


    EXPECT_EQ(
        registry.size(),
        1
    );
}


TEST(
    ResourceRegistryTest,
    DuplicateResourceRegistrationIsRejected
)
{
    ECS::ResourceRegistry registry;


    registry.add<Settings>(
        Settings{}
    );


    EXPECT_DEATH(
        registry.add<Settings>(
            Settings{}
        ),
        "Resource is already registered"
    );
}


TEST(
    WorldResourceTest,
    AddAndGetResource
)
{
    ECS::World world;


    auto& settings =
        world.addResource<Settings>(
            Settings{
                .width = 1920,
                .height = 1080
            }
        );


    EXPECT_EQ(
        settings.width,
        1920
    );

    EXPECT_EQ(
        settings.height,
        1080
    );


    EXPECT_TRUE(
        world.hasResource<Settings>()
    );
}


TEST(
    WorldResourceTest,
    AddResourceWithConstructorArguments
)
{
    ECS::World world;


    auto& counter =
        world.addResource<Counter>(
            100
        );


    EXPECT_EQ(
        counter.value,
        100
    );


    EXPECT_EQ(
        world.resource<Counter>().value,
        100
    );
}


TEST(
    WorldResourceTest,
    TryResourceReturnsNullForMissingResource
)
{
    ECS::World world;


    EXPECT_EQ(
        world.tryResource<Settings>(),
        nullptr
    );
}


TEST(
    WorldResourceTest,
    RemoveResource
)
{
    ECS::World world;


    world.addResource<Settings>(
        Settings{}
    );


    ASSERT_TRUE(
        world.hasResource<Settings>()
    );


    world.removeResource<Settings>();


    EXPECT_FALSE(
        world.hasResource<Settings>()
    );


    EXPECT_EQ(
        world.tryResource<Settings>(),
        nullptr
    );
}


TEST(
    WorldResourceTest,
    ResourceCanBeModifiedThroughWorld
)
{
    ECS::World world;


    world.addResource<Settings>(
        Settings{
            .width = 1280
        }
    );


    world.resource<Settings>().width =
        3840;


    EXPECT_EQ(
        world.resource<Settings>().width,
        3840
    );
}


TEST(
    WorldResourceTest,
    ConstWorldProvidesConstResourceAccess
)
{
    ECS::World world;


    world.addResource<Settings>(
        Settings{
            .width = 1920,
            .height = 1080
        }
    );


    const ECS::World& constWorld =
        world;


    const auto& settings =
        constWorld.resource<Settings>();


    EXPECT_EQ(
        settings.width,
        1920
    );

    EXPECT_EQ(
        settings.height,
        1080
    );
}


TEST(
    WorldResourceTest,
    ResourcePersistsAcrossUpdates
)
{
    ECS::World world;


    world.addResource<Counter>(
        10
    );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        world.resource<Counter>().value,
        10
    );


    world.resource<Counter>().value =
        25;


    world.update(
        0.016F
    );


    EXPECT_EQ(
        world.resource<Counter>().value,
        25
    );
}


TEST(
    SystemContextResourceTest,
    SystemCanAccessResource
)
{
    ECS::World world;

    int observed = 0;


    world.addResource<SystemResource>(
        SystemResource{
            .value = 10
        }
    );


    world.scheduler()
        .add(
            ResourceAccessSystem{
                &observed
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        observed,
        11
    );


    EXPECT_EQ(
        world.resource<SystemResource>().value,
        11
    );
}


TEST(
    SystemContextResourceTest,
    SystemResourceAccessPersistsBetweenFrames
)
{
    ECS::World world;

    int observed = 0;


    world.addResource<SystemResource>(
        SystemResource{
            .value = 0
        }
    );


    world.scheduler()
        .add(
            ResourceAccessSystem{
                &observed
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        observed,
        1
    );


    world.update(
        0.016F
    );


    EXPECT_EQ(
        observed,
        2
    );


    EXPECT_EQ(
        world.resource<SystemResource>().value,
        2
    );
}
