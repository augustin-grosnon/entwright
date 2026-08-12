#include "ECS/Asset/AssetError.hpp"
#include "ECS/Asset/AssetLoader.hpp"
#include "ECS/Asset/AssetManager.hpp"
#include "ECS/Core/Result.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <string>


namespace
{


struct Texture
{
    int width = 0;

    int height = 0;

    std::string path;
};


struct Mesh
{
    int vertices = 0;

    std::string path;
};


struct TextureLoader
{
    static auto load(
        const std::filesystem::path& path
    ) -> ECS::Result<
        Texture,
        ECS::AssetError
    >
    {
        return ECS::Result<
            Texture,
            ECS::AssetError
        >::success(
            Texture{
                .width = 128,
                .height = 64,
                .path = path.string()
            }
        );
    }
};


struct MeshLoader
{
    static auto load(
        const std::filesystem::path& path
    ) -> ECS::Result<
        Mesh,
        ECS::AssetError
    >
    {
        return ECS::Result<
            Mesh,
            ECS::AssetError
        >::success(
            Mesh{
                .vertices = 42,
                .path = path.string()
            }
        );
    }
};


struct FailingTextureLoader
{
    static auto load(
        const std::filesystem::path& /*unused*/
    ) -> ECS::Result<
        Texture,
        ECS::AssetError
    >
    {
        return ECS::Result<
            Texture,
            ECS::AssetError
        >::failure(
            ECS::AssetError::FileReadFailed
        );
    }
};


}


TEST(
    AssetLoaderTest,
    InitiallyHasNoLoaders
)
{
    ECS::AssetLoader loader;


    EXPECT_EQ(
        loader.size(),
        0
    );


    EXPECT_FALSE(
        loader.hasLoader<Texture>()
    );


    EXPECT_FALSE(
        loader.hasLoader<Mesh>()
    );
}


TEST(
    AssetLoaderTest,
    RegistersTypedLoader
)
{
    ECS::AssetLoader loader;


    loader.registerLoader<Texture>(
        TextureLoader{}
    );


    EXPECT_TRUE(
        loader.hasLoader<Texture>()
    );


    EXPECT_FALSE(
        loader.hasLoader<Mesh>()
    );


    EXPECT_EQ(
        loader.size(),
        1
    );
}


TEST(
    AssetLoaderTest,
    RegistersMultipleTypedLoaders
)
{
    ECS::AssetLoader loader;


    loader.registerLoader<Texture>(
        TextureLoader{}
    );


    loader.registerLoader<Mesh>(
        MeshLoader{}
    );


    EXPECT_TRUE(
        loader.hasLoader<Texture>()
    );


    EXPECT_TRUE(
        loader.hasLoader<Mesh>()
    );


    EXPECT_EQ(
        loader.size(),
        2
    );
}


TEST(
    AssetLoaderTest,
    LoadsRegisteredAsset
)
{
    ECS::AssetLoader loader;


    loader.registerLoader<Texture>(
        TextureLoader{}
    );


    auto result =
        loader.load<Texture>(
            "textures/player.png"
        );


    ASSERT_TRUE(
        result
    );


    EXPECT_EQ(
        result.value().width,
        128
    );


    EXPECT_EQ(
        result.value().height,
        64
    );


    EXPECT_EQ(
        result.value().path,
        "textures/player.png"
    );
}


TEST(
    AssetLoaderTest,
    DispatchesToCorrectTypedLoader
)
{
    ECS::AssetLoader loader;


    loader.registerLoader<Texture>(
        TextureLoader{}
    );


    loader.registerLoader<Mesh>(
        MeshLoader{}
    );


    auto textureResult =
        loader.load<Texture>(
            "textures/player.png"
        );


    auto meshResult =
        loader.load<Mesh>(
            "meshes/player.mesh"
        );


    ASSERT_TRUE(
        textureResult
    );


    ASSERT_TRUE(
        meshResult
    );


    EXPECT_EQ(
        textureResult.value().width,
        128
    );


    EXPECT_EQ(
        meshResult.value().vertices,
        42
    );


    EXPECT_EQ(
        textureResult.value().path,
        "textures/player.png"
    );


    EXPECT_EQ(
        meshResult.value().path,
        "meshes/player.mesh"
    );
}


TEST(
    AssetLoaderTest,
    ReturnsErrorWhenLoaderIsNotRegistered
)
{
    ECS::AssetLoader loader;


    auto result =
        loader.load<Texture>(
            "textures/player.png"
        );


    ASSERT_FALSE(
        result
    );


    EXPECT_EQ(
        result.error(),
        ECS::AssetError::LoaderNotRegistered
    );
}


TEST(
    AssetLoaderTest,
    PropagatesLoaderError
)
{
    ECS::AssetLoader loader;


    loader.registerLoader<Texture>(
        FailingTextureLoader{}
    );


    auto result =
        loader.load<Texture>(
            "textures/player.png"
        );


    ASSERT_FALSE(
        result
    );


    EXPECT_EQ(
        result.error(),
        ECS::AssetError::FileReadFailed
    );
}


TEST(
    AssetLoaderTest,
    UnregistersLoader
)
{
    ECS::AssetLoader loader;


    loader.registerLoader<Texture>(
        TextureLoader{}
    );


    ASSERT_TRUE(
        loader.hasLoader<Texture>()
    );


    loader.unregisterLoader<Texture>();


    EXPECT_FALSE(
        loader.hasLoader<Texture>()
    );


    EXPECT_EQ(
        loader.size(),
        0
    );
}


TEST(
    AssetLoaderTest,
    UnregisteringOneLoaderDoesNotAffectAnother
)
{
    ECS::AssetLoader loader;


    loader.registerLoader<Texture>(
        TextureLoader{}
    );


    loader.registerLoader<Mesh>(
        MeshLoader{}
    );


    loader.unregisterLoader<Texture>();


    EXPECT_FALSE(
        loader.hasLoader<Texture>()
    );


    EXPECT_TRUE(
        loader.hasLoader<Mesh>()
    );


    EXPECT_EQ(
        loader.size(),
        1
    );


    auto result =
        loader.load<Mesh>(
            "meshes/player.mesh"
        );


    ASSERT_TRUE(
        result
    );


    EXPECT_EQ(
        result.value().vertices,
        42
    );
}


TEST(
    AssetManagerTest,
    LoadsAssetThroughRegisteredLoader
)
{
    ECS::AssetManager assets;


    assets.registerLoader<Texture>(
        TextureLoader{}
    );


    auto result =
        assets.load<Texture>(
            "textures/player.png"
        );


    ASSERT_TRUE(
        result
    );


    const auto handle =
        result.value();


    EXPECT_TRUE(
        handle.valid()
    );


    EXPECT_TRUE(
        assets.isValid(handle)
    );


    EXPECT_EQ(
        assets.size(),
        1
    );


    auto& texture =
        assets.get(handle);


    EXPECT_EQ(
        texture.width,
        128
    );


    EXPECT_EQ(
        texture.height,
        64
    );


    EXPECT_EQ(
        texture.path,
        "textures/player.png"
    );
}


TEST(
    AssetManagerTest,
    LoadFailureDoesNotCreateAsset
)
{
    ECS::AssetManager assets;


    assets.registerLoader<Texture>(
        FailingTextureLoader{}
    );


    auto result =
        assets.load<Texture>(
            "textures/player.png"
        );


    ASSERT_FALSE(
        result
    );


    EXPECT_EQ(
        result.error(),
        ECS::AssetError::FileReadFailed
    );


    EXPECT_EQ(
        assets.size(),
        0
    );
}


TEST(
    AssetManagerTest,
    MissingLoaderDoesNotCreateAsset
)
{
    ECS::AssetManager assets;


    auto result =
        assets.load<Texture>(
            "textures/player.png"
        );


    ASSERT_FALSE(
        result
    );


    EXPECT_EQ(
        result.error(),
        ECS::AssetError::LoaderNotRegistered
    );


    EXPECT_EQ(
        assets.size(),
        0
    );
}


TEST(
    AssetManagerTest,
    LoadedAssetCanBeRetrievedThroughHandle
)
{
    ECS::AssetManager assets;


    assets.registerLoader<Texture>(
        TextureLoader{}
    );


    auto result =
        assets.load<Texture>(
            "textures/player.png"
        );


    ASSERT_TRUE(
        result
    );


    const auto handle =
        result.value();


    auto* texture =
        assets.tryGet(handle);


    ASSERT_NE(
        texture,
        nullptr
    );


    EXPECT_EQ(
        texture->width,
        128
    );


    EXPECT_EQ(
        texture->height,
        64
    );
}


TEST(
    AssetManagerTest,
    UnregisteringLoaderDoesNotDestroyLoadedAssets
)
{
    ECS::AssetManager assets;


    assets.registerLoader<Texture>(
        TextureLoader{}
    );


    auto result =
        assets.load<Texture>(
            "textures/player.png"
        );


    ASSERT_TRUE(
        result
    );


    const auto handle =
        result.value();


    assets.unregisterLoader<Texture>();


    EXPECT_FALSE(
        assets.hasLoader<Texture>()
    );


    EXPECT_TRUE(
        assets.isValid(handle)
    );


    auto* texture =
        assets.tryGet(handle);


    ASSERT_NE(
        texture,
        nullptr
    );


    EXPECT_EQ(
        texture->path,
        "textures/player.png"
    );
}


TEST(
    AssetManagerTest,
    MultipleAssetsCanBeLoadedWithSameLoader
)
{
    ECS::AssetManager assets;


    assets.registerLoader<Texture>(
        TextureLoader{}
    );


    auto first =
        assets.load<Texture>(
            "textures/player.png"
        );


    auto second =
        assets.load<Texture>(
            "textures/enemy.png"
        );


    ASSERT_TRUE(
        first
    );


    ASSERT_TRUE(
        second
    );


    EXPECT_NE(
        first.value(),
        second.value()
    );


    EXPECT_TRUE(
        assets.isValid(
            first.value()
        )
    );


    EXPECT_TRUE(
        assets.isValid(
            second.value()
        )
    );


    EXPECT_EQ(
        assets.size(),
        2
    );


    EXPECT_EQ(
        assets.get(
            first.value()
        ).path,
        "textures/player.png"
    );


    EXPECT_EQ(
        assets.get(
            second.value()
        ).path,
        "textures/enemy.png"
    );
}


TEST(
    AssetManagerTest,
    LoadedAssetCanBeRemoved
)
{
    ECS::AssetManager assets;


    assets.registerLoader<Texture>(
        TextureLoader{}
    );


    auto result =
        assets.load<Texture>(
            "textures/player.png"
        );


    ASSERT_TRUE(
        result
    );


    const auto handle =
        result.value();


    EXPECT_TRUE(
        assets.isValid(handle)
    );


    assets.remove(handle);


    EXPECT_FALSE(
        assets.isValid(handle)
    );


    EXPECT_EQ(
        assets.tryGet(handle),
        nullptr
    );


    EXPECT_EQ(
        assets.size(),
        0
    );
}
