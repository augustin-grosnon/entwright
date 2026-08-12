#pragma once

#include "ECS/Asset/Asset.hpp"
#include "ECS/Asset/AssetHandle.hpp"
#include "ECS/Asset/AssetHolder.hpp"
#include "ECS/Asset/IAsset.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"

#include <cassert>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>


namespace ECS
{


class AssetRegistry
{
private:

    struct AssetEntry
    {
        std::unique_ptr<IAsset> asset;

        TypeID type;

        AssetGeneration generation = 1;
    };


public:

    AssetRegistry() = default;

    AssetRegistry(
        const AssetRegistry&
    ) = delete;

    AssetRegistry(
        AssetRegistry&&
    ) noexcept = default;

    auto operator=(
        const AssetRegistry&
    ) -> AssetRegistry& = delete;

    auto operator=(
        AssetRegistry&&
    ) noexcept -> AssetRegistry& = default;

    ~AssetRegistry() = default;


    template<Asset T, typename... Args>
    [[nodiscard]]
    auto add(
        Args&&... args
    ) -> AssetHandle<T>
    {
        auto holder =
            std::make_unique<
                AssetHolder<T>
            >(
                std::forward<Args>(args)...
            );


        const auto index =
            acquireSlot();


        auto& entry =
            assets_[index];


        entry.asset =
            std::move(holder);

        entry.type =
            TypeRegistry::id<T>();


        return AssetHandle<T>{
            index,
            entry.generation
        };
    }


    template<Asset T>
    [[nodiscard]]
    auto add(
        T asset
    ) -> AssetHandle<T>
    {
        auto holder =
            std::make_unique<
                AssetHolder<T>
            >(
                std::move(asset)
            );


        const auto index =
            acquireSlot();


        auto& entry =
            assets_[index];


        entry.asset =
            std::move(holder);

        entry.type =
            TypeRegistry::id<T>();


        return AssetHandle<T>{
            index,
            entry.generation
        };
    }


    template<Asset T>
    auto remove(
        AssetHandle<T> handle
    ) -> void
    {
        if (!isValid(handle))
        {
            return;
        }


        auto& entry =
            assets_[handle.index()];


        entry.asset.reset();

        ++entry.generation;


        if (entry.generation == 0)
        {
            entry.generation = 1;
        }


        freeSlots_.push_back(
            handle.index()
        );
    }


    template<Asset T>
    [[nodiscard]]
    auto isValid(
        AssetHandle<T> handle
    ) const -> bool
    {
        if (!handle.valid())
        {
            return false;
        }


        if (
            handle.index()
            >=
            assets_.size()
        )
        {
            return false;
        }


        const auto& entry =
            assets_[handle.index()];


        return
            entry.asset != nullptr
            &&
            entry.generation ==
                handle.generation()
            &&
            entry.type ==
                TypeRegistry::id<T>();
    }


    template<Asset T>
    [[nodiscard]]
    auto get(
        AssetHandle<T> handle
    ) -> T&
    {
        assert(
            isValid(handle)
            &&
            "Requested asset handle is invalid"
        );


        auto& entry =
            assets_[handle.index()];


        auto* holder =
            static_cast<
                AssetHolder<T>*
            >(
                entry.asset.get()
            );


        return holder->get();
    }


    template<Asset T>
    [[nodiscard]]
    auto get(
        AssetHandle<T> handle
    ) const -> const T&
    {
        assert(
            isValid(handle)
            &&
            "Requested asset handle is invalid"
        );


        const auto& entry =
            assets_[handle.index()];


        const auto* holder =
            static_cast<
                const AssetHolder<T>*
            >(
                entry.asset.get()
            );


        return holder->get();
    }


    template<Asset T>
    [[nodiscard]]
    auto tryGet(
        AssetHandle<T> handle
    ) -> T*
    {
        if (!isValid(handle))
        {
            return nullptr;
        }


        auto& entry =
            assets_[handle.index()];


        auto* holder =
            static_cast<
                AssetHolder<T>*
            >(
                entry.asset.get()
            );


        return &holder->get();
    }


    template<Asset T>
    [[nodiscard]]
    auto tryGet(
        AssetHandle<T> handle
    ) const -> const T*
    {
        if (!isValid(handle))
        {
            return nullptr;
        }


        const auto& entry =
            assets_[handle.index()];


        const auto* holder =
            static_cast<
                const AssetHolder<T>*
            >(
                entry.asset.get()
            );


        return &holder->get();
    }


    [[nodiscard]]
    auto size() const
        -> std::size_t;


private:

    [[nodiscard]]
    auto acquireSlot()
        -> AssetIndex;


    std::vector<AssetEntry> assets_;

    std::vector<AssetIndex> freeSlots_;
};


}
