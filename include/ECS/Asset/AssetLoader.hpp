#ifndef ECS_ASSET_ASSETLOADER_HPP
#define ECS_ASSET_ASSETLOADER_HPP

#include "ECS/Asset/Asset.hpp"
#include "ECS/Asset/AssetError.hpp"
#include "ECS/Core/Result.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"

#include <cassert>
#include <concepts>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <unordered_map>
#include <utility>

namespace ECS
{

template <typename T, typename Loader>
concept AssetLoaderFor = Asset<T> && requires(Loader& loader, const std::filesystem::path& path) {
    { loader.load(path) } -> std::same_as<Result<T, AssetError>>;
};

class AssetLoader
{
private:

    struct ILoader
    {
        ILoader() = default;

        ILoader(const ILoader&) = delete;

        ILoader(ILoader&&) = delete;

        auto operator=(const ILoader&) -> ILoader& = delete;

        auto operator=(ILoader&&) -> ILoader& = delete;

        virtual ~ILoader() = default;
    };

    template <typename T> struct TypedLoaderBase : ILoader
    {
        virtual auto load(const std::filesystem::path& path) -> Result<T, AssetError> = 0;
    };

    template <typename T, typename Loader> struct TypedLoader final : TypedLoaderBase<T>
    {
        explicit TypedLoader(
            Loader loader
        )
            : loader(std::move(loader))
        {
        }

        auto load(
            const std::filesystem::path& path
        ) -> Result<T, AssetError> override
        {
            return loader.load(path);
        }

        Loader loader;
    };

public:

    AssetLoader() = default;

    AssetLoader(const AssetLoader&) = delete;

    AssetLoader(AssetLoader&&) noexcept = default;

    auto operator=(const AssetLoader&) -> AssetLoader& = delete;

    auto operator=(AssetLoader&&) noexcept -> AssetLoader& = default;

    ~AssetLoader() = default;

    template <Asset T, typename Loader>
        requires AssetLoaderFor<T, Loader>
    auto registerLoader(
        Loader loader
    ) -> void
    {
        const auto id = TypeRegistry::id<T>();

        assert(!loaders_.contains(id) && "Asset loader is already registered");

        if (loaders_.contains(id))
        {
            return;
        }

        loaders_.emplace(id, std::make_unique<TypedLoader<T, Loader>>(std::move(loader)));
    }

    template <Asset T> auto unregisterLoader() -> void
    {
        loaders_.erase(TypeRegistry::id<T>());
    }

    template <Asset T>
    [[nodiscard]]
    auto hasLoader() const -> bool
    {
        return loaders_.contains(TypeRegistry::id<T>());
    }

    template <Asset T>
    [[nodiscard]]
    auto load(
        const std::filesystem::path& path
    ) -> Result<T, AssetError>
    {
        const auto id = TypeRegistry::id<T>();

        const auto iterator = loaders_.find(id);

        if (iterator == loaders_.end())
        {
            return Result<T, AssetError>::failure(AssetError::LoaderNotRegistered);
        }

        auto* loader = static_cast<TypedLoaderBase<T>*>(iterator->second.get());

        return loader->load(path);
    }

    [[nodiscard]]
    auto size() const -> std::size_t;

private:

    std::unordered_map<TypeID, std::unique_ptr<ILoader>> loaders_;
};

} // namespace ECS

#endif // ECS_ASSET_ASSETLOADER_HPP
