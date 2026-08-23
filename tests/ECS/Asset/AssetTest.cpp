#include "ECS/Asset/AssetHandle.hpp"
#include "ECS/Asset/AssetManager.hpp"
#include "ECS/Asset/AssetRegistry.hpp"
#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World/World.hpp"

#include <gtest/gtest.h>

#include <functional>
#include <string>
#include <utility>


namespace
{


struct Texture
{
    int width = 0;

    int height = 0;

    std::string name;
};


struct Mesh
{
    int vertices = 0;
};


struct Material
{
    int value = 0;
};


struct AssetState
{
    ECS::AssetHandle<Texture> texture;

    int width = 0;

    int height = 0;

    bool found = false;
};


}


TEST(
    AssetHandleTest,
    DefaultHandleIsInvalid
)
{
    const ECS::AssetHandle<Texture> handle;


    EXPECT_FALSE(
        handle.valid()
    );

    EXPECT_EQ(
        handle.index(),
        ECS::AssetHandle<Texture>::invalidIndex
    );

    EXPECT_EQ(
        handle.generation(),
        0
    );
}


TEST(
    AssetHandleTest,
    ConstructedHandleIsValid
)
{
    const ECS::AssetHandle<Texture> handle{
        42,
        7
    };


    EXPECT_TRUE(
        handle.valid()
    );

    EXPECT_EQ(
        handle.index(),
        42
    );

    EXPECT_EQ(
        handle.generation(),
        7
    );
}


TEST(
    AssetHandleTest,
    HandlesCompareByIndexAndGeneration
)
{
    const ECS::AssetHandle<Texture> first{
        4,
        2
    };

    const ECS::AssetHandle<Texture> same{
        4,
        2
    };

    const ECS::AssetHandle<Texture> differentGeneration{
        4,
        3
    };

    const ECS::AssetHandle<Texture> differentIndex{
        5,
        2
    };


    EXPECT_EQ(
        first,
        same
    );

    EXPECT_NE(
        first,
        differentGeneration
    );

    EXPECT_NE(
        first,
        differentIndex
    );
}


TEST(
    AssetHandleTest,
    HandlesCanBeHashed
)
{
    const ECS::AssetHandle<Texture> first{
        4,
        2
    };

    const ECS::AssetHandle<Texture> same{
        4,
        2
    };


    EXPECT_EQ(
        std::hash<ECS::AssetHandle<Texture>>{}(first),
        std::hash<ECS::AssetHandle<Texture>>{}(same)
    );
}


TEST(
    AssetRegistryTest,
    StartsEmpty
)
{
    ECS::AssetRegistry registry;


    EXPECT_EQ(
        registry.size(),
        0
    );
}


TEST(
    AssetRegistryTest,
    AddsAssetFromConstructorArguments
)
{
    ECS::AssetRegistry registry;


    const auto handle =
        registry.add<Texture>(
            1920,
            1080,
            "player"
        );


    EXPECT_TRUE(
        registry.isValid(handle)
    );

    EXPECT_EQ(
        registry.size(),
        1
    );


    const auto& texture =
        registry.get(handle);


    EXPECT_EQ(
        texture.width,
        1920
    );

    EXPECT_EQ(
        texture.height,
        1080
    );

    EXPECT_EQ(
        texture.name,
        "player"
    );
}


TEST(
    AssetRegistryTest,
    AddsExistingAssetObject
)
{
    ECS::AssetRegistry registry;


    Texture texture{
        .width = 1280,
        .height = 720,
        .name = "background"
    };


    const auto handle =
        registry.add(
            std::move(texture)
        );


    ASSERT_TRUE(
        registry.isValid(handle)
    );


    const auto& result =
        registry.get(handle);


    EXPECT_EQ(
        result.width,
        1280
    );

    EXPECT_EQ(
        result.height,
        720
    );

    EXPECT_EQ(
        result.name,
        "background"
    );
}


TEST(
    AssetRegistryTest,
    ReturnsSameStoredObject
)
{
    ECS::AssetRegistry registry;


    const auto handle =
        registry.add<Texture>(
            100,
            200,
            "texture"
        );


    auto& first =
        registry.get(handle);

    auto& second =
        registry.get(handle);


    EXPECT_EQ(
        &first,
        &second
    );
}


TEST(
    AssetRegistryTest,
    TryGetReturnsStoredAsset
)
{
    ECS::AssetRegistry registry;


    const auto handle =
        registry.add<Texture>(
            64,
            64,
            "icon"
        );


    auto* texture =
        registry.tryGet(handle);


    ASSERT_NE(
        texture,
        nullptr
    );


    EXPECT_EQ(
        texture->width,
        64
    );

    EXPECT_EQ(
        texture->height,
        64
    );
}


TEST(
    AssetRegistryTest,
    TryGetReturnsNullForInvalidHandle
)
{
    ECS::AssetRegistry registry;


    const ECS::AssetHandle<Texture> handle;


    EXPECT_EQ(
        registry.tryGet(handle),
        nullptr
    );
}


TEST(
    AssetRegistryTest,
    IsValidRejectsDefaultHandle
)
{
    ECS::AssetRegistry registry;


    const ECS::AssetHandle<Texture> handle;


    EXPECT_FALSE(
        registry.isValid(handle)
    );
}


TEST(
    AssetRegistryTest,
    RemoveInvalidatesHandle
)
{
    ECS::AssetRegistry registry;


    const auto handle =
        registry.add<Texture>(
            100,
            100,
            "temporary"
        );


    ASSERT_TRUE(
        registry.isValid(handle)
    );


    registry.remove(handle);


    EXPECT_FALSE(
        registry.isValid(handle)
    );

    EXPECT_EQ(
        registry.tryGet(handle),
        nullptr
    );

    EXPECT_EQ(
        registry.size(),
        0
    );
}


TEST(
    AssetRegistryTest,
    RemovingInvalidHandleDoesNothing
)
{
    ECS::AssetRegistry registry;


    const auto handle =
        registry.add<Texture>(
            100,
            100,
            "texture"
        );


    const ECS::AssetHandle<Texture> invalid;


    registry.remove(invalid);


    EXPECT_TRUE(
        registry.isValid(handle)
    );

    EXPECT_EQ(
        registry.size(),
        1
    );
}


TEST(
    AssetRegistryTest,
    RemovalIncrementsGeneration
)
{
    ECS::AssetRegistry registry;


    const auto first =
        registry.add<Texture>(
            100,
            100,
            "first"
        );


    const auto firstGeneration =
        first.generation();


    registry.remove(first);


    const auto second =
        registry.add<Texture>(
            200,
            200,
            "second"
        );


    EXPECT_EQ(
        second.index(),
        first.index()
    );

    EXPECT_GT(
        second.generation(),
        firstGeneration
    );

    EXPECT_FALSE(
        registry.isValid(first)
    );

    EXPECT_TRUE(
        registry.isValid(second)
    );
}


TEST(
    AssetRegistryTest,
    ReusesFreedSlots
)
{
    ECS::AssetRegistry registry;


    const auto first =
        registry.add<Texture>(
            100,
            100,
            "first"
        );


    registry.remove(first);


    const auto second =
        registry.add<Texture>(
            200,
            200,
            "second"
        );


    EXPECT_EQ(
        second.index(),
        first.index()
    );
}


TEST(
    AssetRegistryTest,
    StaleHandleCannotAccessReusedSlot
)
{
    ECS::AssetRegistry registry;


    const auto oldHandle =
        registry.add<Texture>(
            100,
            100,
            "old"
        );


    registry.remove(oldHandle);


    const auto newHandle =
        registry.add<Texture>(
            200,
            200,
            "new"
        );


    ASSERT_EQ(
        oldHandle.index(),
        newHandle.index()
    );

    EXPECT_NE(
        oldHandle.generation(),
        newHandle.generation()
    );

    EXPECT_FALSE(
        registry.isValid(oldHandle)
    );

    EXPECT_EQ(
        registry.tryGet(oldHandle),
        nullptr
    );


    auto* texture =
        registry.tryGet(newHandle);


    ASSERT_NE(
        texture,
        nullptr
    );


    EXPECT_EQ(
        texture->name,
        "new"
    );
}


TEST(
    AssetRegistryTest,
    DifferentAssetTypesUseIndependentHandles
)
{
    ECS::AssetRegistry registry;


    const auto texture =
        registry.add<Texture>(
            100,
            100,
            "texture"
        );

    const auto mesh =
        registry.add<Mesh>(
            300
        );


    EXPECT_TRUE(
        registry.isValid(texture)
    );

    EXPECT_TRUE(
        registry.isValid(mesh)
    );


    const ECS::AssetHandle<Texture> wrongType{
        mesh.index(),
        mesh.generation()
    };


    EXPECT_FALSE(
        registry.isValid(wrongType)
    );

    EXPECT_EQ(
        registry.tryGet(wrongType),
        nullptr
    );
}


TEST(
    AssetRegistryTest,
    MultipleAssetsOfSameTypeCanExist
)
{
    ECS::AssetRegistry registry;


    const auto first =
        registry.add<Texture>(
            100,
            100,
            "first"
        );

    const auto second =
        registry.add<Texture>(
            200,
            200,
            "second"
        );


    ASSERT_TRUE(
        registry.isValid(first)
    );

    ASSERT_TRUE(
        registry.isValid(second)
    );


    EXPECT_NE(
        first,
        second
    );

    EXPECT_EQ(
        registry.get(first).name,
        "first"
    );

    EXPECT_EQ(
        registry.get(second).name,
        "second"
    );

    EXPECT_EQ(
        registry.size(),
        2
    );
}


TEST(
    AssetRegistryTest,
    SizeCountsOnlyLiveAssets
)
{
    ECS::AssetRegistry registry;


    const auto first =
        registry.add<Texture>(
            100,
            100,
            "first"
        );

    const auto second =
        registry.add<Texture>(
            200,
            200,
            "second"
        );

    const auto mesh =
        registry.add<Mesh>(
            300
        );


    EXPECT_EQ(
        registry.size(),
        3
    );


    registry.remove(second);


    EXPECT_EQ(
        registry.size(),
        2
    );


    registry.remove(first);


    EXPECT_EQ(
        registry.size(),
        1
    );


    registry.remove(mesh);


    EXPECT_EQ(
        registry.size(),
        0
    );
}


TEST(
    AssetRegistryTest,
    RemovingOneAssetDoesNotAffectOthers
)
{
    ECS::AssetRegistry registry;


    const auto first =
        registry.add<Texture>(
            100,
            100,
            "first"
        );

    const auto second =
        registry.add<Texture>(
            200,
            200,
            "second"
        );


    registry.remove(first);


    EXPECT_FALSE(
        registry.isValid(first)
    );

    EXPECT_TRUE(
        registry.isValid(second)
    );

    EXPECT_EQ(
        registry.get(second).name,
        "second"
    );
}


TEST(
    AssetRegistryTest,
    ConstAccessReturnsConstAsset
)
{
    ECS::AssetRegistry registry;


    const auto handle =
        registry.add<Texture>(
            1920,
            1080,
            "screen"
        );


    const auto& constRegistry =
        registry;


    const auto& texture =
        constRegistry.get(handle);


    EXPECT_EQ(
        texture.width,
        1920
    );

    EXPECT_EQ(
        texture.height,
        1080
    );

    EXPECT_EQ(
        texture.name,
        "screen"
    );


    const auto* result =
        constRegistry.tryGet(handle);


    ASSERT_NE(
        result,
        nullptr
    );


    EXPECT_EQ(
        result->width,
        1920
    );
}


TEST(
    AssetRegistryTest,
    GenerationDoesNotBecomeZeroAfterWraparound
)
{
    ECS::AssetRegistry registry;


    const auto handle =
        registry.add<Texture>(
            1,
            1,
            "texture"
        );


    registry.remove(handle);


    const auto replacement =
        registry.add<Texture>(
            2,
            2,
            "replacement"
        );


    EXPECT_NE(
        replacement.generation(),
        0
    );
}


TEST(
    AssetManagerTest,
    StartsEmpty
)
{
    ECS::AssetManager manager;


    EXPECT_EQ(
        manager.size(),
        0
    );
}


TEST(
    AssetManagerTest,
    AddsAssetFromConstructorArguments
)
{
    ECS::AssetManager manager;


    const auto handle =
        manager.add<Texture>(
            1920,
            1080,
            "texture"
        );


    EXPECT_TRUE(
        manager.isValid(handle)
    );

    EXPECT_EQ(
        manager.size(),
        1
    );


    EXPECT_EQ(
        manager.get(handle).width,
        1920
    );
}


TEST(
    AssetManagerTest,
    AddsExistingAssetObject
)
{
    ECS::AssetManager manager;


    Texture texture{
        .width = 800,
        .height = 600,
        .name = "window"
    };


    const auto handle =
        manager.add(
            std::move(texture)
        );


    ASSERT_TRUE(
        manager.isValid(handle)
    );


    EXPECT_EQ(
        manager.get(handle).width,
        800
    );

    EXPECT_EQ(
        manager.get(handle).height,
        600
    );

    EXPECT_EQ(
        manager.get(handle).name,
        "window"
    );
}


TEST(
    AssetManagerTest,
    TryGetReturnsNullForInvalidHandle
)
{
    ECS::AssetManager manager;


    const ECS::AssetHandle<Texture> handle;


    EXPECT_EQ(
        manager.tryGet(handle),
        nullptr
    );
}


TEST(
    AssetManagerTest,
    RemovesAsset
)
{
    ECS::AssetManager manager;


    const auto handle =
        manager.add<Texture>(
            100,
            100,
            "texture"
        );


    ASSERT_TRUE(
        manager.isValid(handle)
    );


    manager.unload(handle);


    EXPECT_FALSE(
        manager.isValid(handle)
    );

    EXPECT_EQ(
        manager.tryGet(handle),
        nullptr
    );

    EXPECT_EQ(
        manager.size(),
        0
    );
}


TEST(
    AssetManagerTest,
    ReturnsSameStoredObject
)
{
    ECS::AssetManager manager;


    const auto handle =
        manager.add<Texture>(
            100,
            100,
            "texture"
        );


    auto& first =
        manager.get(handle);

    auto& second =
        manager.get(handle);


    EXPECT_EQ(
        &first,
        &second
    );
}


TEST(
    AssetManagerTest,
    ConstAccessReturnsConstAsset
)
{
    ECS::AssetManager manager;


    const auto handle =
        manager.add<Texture>(
            100,
            100,
            "texture"
        );


    const auto& constManager =
        manager;


    const auto& texture =
        constManager.get(handle);


    EXPECT_EQ(
        texture.width,
        100
    );


    const auto* result =
        constManager.tryGet(handle);


    ASSERT_NE(
        result,
        nullptr
    );


    EXPECT_EQ(
        result->height,
        100
    );
}


TEST(
    WorldAssetTest,
    WorldExposesAssetManager
)
{
    ECS::World world;


    auto& assets =
        world.assets();


    const auto handle =
        assets.add<Texture>(
            1920,
            1080,
            "world"
        );


    EXPECT_TRUE(
        assets.isValid(handle)
    );

    EXPECT_EQ(
        assets.get(handle).name,
        "world"
    );
}


TEST(
    WorldAssetTest,
    AssetsSurviveWorldUpdates
)
{
    ECS::World world;


    const auto handle =
        world.assets().add<Texture>(
            1920,
            1080,
            "persistent"
        );


    world.update(
        0.016F
    );


    ASSERT_TRUE(
        world.assets().isValid(handle)
    );


    EXPECT_EQ(
        world.assets().get(handle).width,
        1920
    );

    EXPECT_EQ(
        world.assets().get(handle).height,
        1080
    );
}


TEST(
    WorldAssetTest,
    SystemContextCanAccessAsset
)
{
    ECS::World world;


    AssetState state;


    state.texture =
        world.assets().add<Texture>(
            640,
            480,
            "system"
        );


    struct AssetSystem
    {
        AssetState* state = nullptr;


        void operator()(
            ECS::SystemContext& context
        ) const
        {
            auto& texture =
                context.asset(
                    state->texture
                );


            state->width =
                texture.width;

            state->height =
                texture.height;

            state->found = true;
        }
    };


    world.scheduler()
        .add(
            AssetSystem{
                .state = &state
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_TRUE(
        state.found
    );

    EXPECT_EQ(
        state.width,
        640
    );

    EXPECT_EQ(
        state.height,
        480
    );
}


TEST(
    WorldAssetTest,
    SystemContextTryAssetReturnsAsset
)
{
    ECS::World world;


    AssetState state;


    state.texture =
        world.assets().add<Texture>(
            800,
            600,
            "system"
        );


    struct AssetSystem
    {
        AssetState* state = nullptr;


        void operator()(
            ECS::SystemContext& context
        ) const
        {
            auto* texture =
                context.tryAsset(
                    state->texture
                );


            state->found =
                texture != nullptr;


            if (texture != nullptr)
            {
                state->width =
                    texture->width;

                state->height =
                    texture->height;
            }
        }
    };


    world.scheduler()
        .add(
            AssetSystem{
                .state = &state
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_TRUE(
        state.found
    );

    EXPECT_EQ(
        state.width,
        800
    );

    EXPECT_EQ(
        state.height,
        600
    );
}


TEST(
    WorldAssetTest,
    SystemContextTryAssetReturnsNullForInvalidHandle
)
{
    ECS::World world;


    AssetState state;


    state.texture =
        ECS::AssetHandle<Texture>{};


    struct AssetSystem
    {
        AssetState* state = nullptr;


        void operator()(
            ECS::SystemContext& context
        ) const
        {
            state->found =
                context.tryAsset(
                    state->texture
                ) != nullptr;
        }
    };


    world.scheduler()
        .add(
            AssetSystem{
                .state = &state
            }
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    EXPECT_FALSE(
        state.found
    );
}


TEST(
    WorldAssetTest,
    SystemContextConstAssetAccessIsSupported
)
{
    ECS::World world;


    const auto handle =
        world.assets().add<Texture>(
            1024,
            768,
            "const"
        );


    struct AssetSystem
    {
        const ECS::AssetHandle<Texture>* handle = nullptr;

        int width = 0;

        int height = 0;


        void operator()(
            const ECS::SystemContext& context
        )
        {
            const auto& texture =
                context.asset(
                    *handle
                );


            width =
                texture.width;

            height =
                texture.height;
        }
    };


    auto system =
        AssetSystem{
            .handle = &handle
        };


    world.scheduler()
        .add(
            system
        )
        .at(
            ECS::SystemPhase::Gameplay
        );


    world.update(
        0.016F
    );


    auto* registered =
        world.scheduler().get<AssetSystem>();


    ASSERT_NE(
        registered,
        nullptr
    );


    EXPECT_EQ(
        registered->width,
        1024
    );

    EXPECT_EQ(
        registered->height,
        768
    );
}
