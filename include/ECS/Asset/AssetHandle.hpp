#pragma once


#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>


namespace ECS
{


using AssetIndex = std::uint32_t;

using AssetGeneration = std::uint32_t;


template<typename T>
class AssetHandle
{
public:

    constexpr AssetHandle() = default;


    constexpr AssetHandle(
        AssetIndex index,
        AssetGeneration generation
    )
        :
        index_(index),
        generation_(generation)
    {
    }


    [[nodiscard]]
    constexpr auto index() const
        -> AssetIndex
    {
        return index_;
    }


    [[nodiscard]]
    constexpr auto generation() const
        -> AssetGeneration
    {
        return generation_;
    }


    [[nodiscard]]
    constexpr auto valid() const
        -> bool
    {
        return index_ != invalidIndex;
    }


    constexpr auto operator==(
        const AssetHandle&
    ) const -> bool = default;


    static constexpr AssetIndex invalidIndex =
        std::numeric_limits<AssetIndex>::max();


private:

    AssetIndex index_ = invalidIndex;

    AssetGeneration generation_ = 0;
};


}


namespace std
{


template<typename T>
struct hash<ECS::AssetHandle<T>>
{
    [[nodiscard]]
    auto operator()(
        const ECS::AssetHandle<T>& handle
    ) const noexcept
        -> std::size_t
    {
        const auto index =
            std::hash<ECS::AssetIndex>{}(
                handle.index()
            );


        const auto generation =
            std::hash<ECS::AssetGeneration>{}(
                handle.generation()
            );


        return index
            ^ (
                generation
                + 0x9e3779b9
                + (index << 6)
                + (index >> 2)
            );
    }
};


}
