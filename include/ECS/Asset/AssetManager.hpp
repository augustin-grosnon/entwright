#pragma once

#include "ECS/Asset/Asset.hpp"
#include "ECS/Asset/AssetHandle.hpp"
#include "ECS/Asset/AssetRegistry.hpp"

#include <cstddef>
#include <utility>


namespace ECS
{


class AssetManager
{
public:

    AssetManager() = default;

    AssetManager(
        const AssetManager&
    ) = delete;

    AssetManager(
        AssetManager&&
    ) noexcept = default;

    auto operator=(
        const AssetManager&
    ) -> AssetManager& = delete;

    auto operator=(
        AssetManager&&
    ) noexcept -> AssetManager& = default;

    ~AssetManager() = default;


    template<Asset T, typename... Args>
    [[nodiscard]]
    auto add(
        Args&&... args
    ) -> AssetHandle<T>
    {
        return registry_.add<T>(
            std::forward<Args>(args)...
        );
    }

    template<Asset T>
    [[nodiscard]]
    auto add(
        T asset
    ) -> AssetHandle<T>
    {
        return registry_.add<T>(
            std::move(asset)
        );
    }


    template<Asset T>
    auto remove(
        AssetHandle<T> handle
    ) -> void
    {
        registry_.remove(
            handle
        );
    }


    template<Asset T>
    [[nodiscard]]
    auto isValid(
        AssetHandle<T> handle
    ) const -> bool
    {
        return registry_.isValid(
            handle
        );
    }


    template<Asset T>
    [[nodiscard]]
    auto get(
        AssetHandle<T> handle
    ) -> T&
    {
        return registry_.get(
            handle
        );
    }


    template<Asset T>
    [[nodiscard]]
    auto get(
        AssetHandle<T> handle
    ) const -> const T&
    {
        return registry_.get(
            handle
        );
    }


    template<Asset T>
    [[nodiscard]]
    auto tryGet(
        AssetHandle<T> handle
    ) -> T*
    {
        return registry_.tryGet(
            handle
        );
    }


    template<Asset T>
    [[nodiscard]]
    auto tryGet(
        AssetHandle<T> handle
    ) const -> const T*
    {
        return registry_.tryGet(
            handle
        );
    }


    [[nodiscard]]
    auto size() const
        -> std::size_t;


private:

    AssetRegistry registry_;
};


}

// * later we will include loading here, making actually different from the AssetRegistry
