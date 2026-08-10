#include "ECS/Resource/ResourceRegistry.hpp"

#include <gtest/gtest.h>


namespace
{


struct Settings
{
    int width = 0;

    int height = 0;

    bool fullscreen = false;
};


struct PhysicsWorld
{
    PhysicsWorld(
        int gravity,
        float timestep
    )
        :
        gravity(gravity),
        timestep(timestep)
    {
    }


    int gravity;

    float timestep;
};


struct NonCopyableResource
{
    NonCopyableResource() = default;

    NonCopyableResource(
        const NonCopyableResource&
    ) = delete;

    NonCopyableResource(
        NonCopyableResource&&
    ) noexcept = default;

    auto operator=(
        const NonCopyableResource&
    ) -> NonCopyableResource& = delete;

    auto operator=(
        NonCopyableResource&&
    ) noexcept -> NonCopyableResource& = default;
};


}


TEST(
    ResourceRegistryTest,
    StartsEmpty
)
{
    ECS::ResourceRegistry resources;


    EXPECT_EQ(
        resources.size(),
        0
    );
}


TEST(
    ResourceRegistryTest,
    AddsResourceWithConstructorArguments
)
{
    ECS::ResourceRegistry resources;


    auto& physics =
        resources.add<PhysicsWorld>(
            10,
            0.016F
        );


    EXPECT_EQ(
        physics.gravity,
        10
    );

    EXPECT_FLOAT_EQ(
        physics.timestep,
        0.016F
    );

    EXPECT_EQ(
        resources.size(),
        1
    );
}


TEST(
    ResourceRegistryTest,
    AddsExistingObject
)
{
    ECS::ResourceRegistry resources;


    Settings settings{
        .width = 1920,
        .height = 1080,
        .fullscreen = true
    };


    auto& result =
        resources.add(
            settings
        );


    EXPECT_EQ(
        result.width,
        1920
    );

    EXPECT_EQ(
        result.height,
        1080
    );

    EXPECT_TRUE(
        result.fullscreen
    );
}


TEST(
    ResourceRegistryTest,
    HasReturnsCorrectState
)
{
    ECS::ResourceRegistry resources;


    EXPECT_FALSE(
        resources.has<Settings>()
    );


    resources.add<Settings>();


    EXPECT_TRUE(
        resources.has<Settings>()
    );
}


TEST(
    ResourceRegistryTest,
    GetReturnsRegisteredResource
)
{
    ECS::ResourceRegistry resources;


    auto& settings =
        resources.add<Settings>(
            1920,
            1080,
            true
        );


    auto& result =
        resources.get<Settings>();


    EXPECT_EQ(
        &result,
        &settings
    );
}


TEST(
    ResourceRegistryTest,
    GetReturnsMutableResource
)
{
    ECS::ResourceRegistry resources;


    resources.add<Settings>();


    auto& settings =
        resources.get<Settings>();


    settings.width = 2560;


    EXPECT_EQ(
        resources.get<Settings>().width,
        2560
    );
}


TEST(
    ResourceRegistryTest,
    TryGetReturnsNullForMissingResource
)
{
    ECS::ResourceRegistry resources;


    EXPECT_EQ(
        resources.tryGet<Settings>(),
        nullptr
    );
}


TEST(
    ResourceRegistryTest,
    TryGetReturnsRegisteredResource
)
{
    ECS::ResourceRegistry resources;


    auto& settings =
        resources.add<Settings>();


    auto* result =
        resources.tryGet<Settings>();


    ASSERT_NE(
        result,
        nullptr
    );


    EXPECT_EQ(
        result,
        &settings
    );
}


TEST(
    ResourceRegistryTest,
    ConstAccessReturnsConstReference
)
{
    ECS::ResourceRegistry resources;


    resources.add<Settings>(
        1920,
        1080,
        false
    );


    const auto& constResources =
        resources;


    const auto& settings =
        constResources.get<Settings>();


    EXPECT_EQ(
        settings.width,
        1920
    );

    EXPECT_EQ(
        settings.height,
        1080
    );

    EXPECT_FALSE(
        settings.fullscreen
    );
}


TEST(
    ResourceRegistryTest,
    ConstTryGetReturnsConstPointer
)
{
    ECS::ResourceRegistry resources;


    resources.add<Settings>(
        1920,
        1080,
        false
    );


    const auto& constResources =
        resources;


    const auto* settings =
        constResources.tryGet<Settings>();


    ASSERT_NE(
        settings,
        nullptr
    );


    EXPECT_EQ(
        settings->width,
        1920
    );
}


TEST(
    ResourceRegistryTest,
    RemoveDeletesResource
)
{
    ECS::ResourceRegistry resources;


    resources.add<Settings>();


    ASSERT_TRUE(
        resources.has<Settings>()
    );


    resources.remove<Settings>();


    EXPECT_FALSE(
        resources.has<Settings>()
    );

    EXPECT_EQ(
        resources.tryGet<Settings>(),
        nullptr
    );

    EXPECT_EQ(
        resources.size(),
        0
    );
}


TEST(
    ResourceRegistryTest,
    DifferentTypesHaveIndependentStorage
)
{
    ECS::ResourceRegistry resources;


    auto& settings =
        resources.add<Settings>();


    auto& physics =
        resources.add<PhysicsWorld>(
            10,
            0.016F
        );


    EXPECT_EQ(
        resources.size(),
        2
    );

    EXPECT_EQ(
        &resources.get<Settings>(),
        &settings
    );

    EXPECT_EQ(
        &resources.get<PhysicsWorld>(),
        &physics
    );
}


TEST(
    ResourceRegistryTest,
    SupportsNonCopyableResources
)
{
    ECS::ResourceRegistry resources;


    auto& resource =
        resources.add<NonCopyableResource>();


    EXPECT_EQ(
        &resource,
        resources.tryGet<NonCopyableResource>()
    );
}


TEST(
    ResourceRegistryTest,
    RemovingOneResourceDoesNotAffectAnother
)
{
    ECS::ResourceRegistry resources;


    resources.add<Settings>();


    resources.add<PhysicsWorld>(
        10,
        0.016F
    );


    resources.remove<Settings>();


    EXPECT_FALSE(
        resources.has<Settings>()
    );

    EXPECT_TRUE(
        resources.has<PhysicsWorld>()
    );
}
