#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>


namespace ECS
{


using SceneIndex = std::uint32_t;

using SceneGeneration = std::uint32_t;


class SceneHandle
{
public:

    constexpr SceneHandle() = default;


    constexpr SceneHandle(
        SceneIndex index,
        SceneGeneration generation
    )
        :
        index_(index),
        generation_(generation)
    {
    }


    [[nodiscard]]
    constexpr auto index() const
        -> SceneIndex
    {
        return index_;
    }


    [[nodiscard]]
    constexpr auto generation() const
        -> SceneGeneration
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
        const SceneHandle&
    ) const -> bool = default;


    static constexpr SceneIndex invalidIndex =
        std::numeric_limits<SceneIndex>::max();


private:

    SceneIndex index_ = invalidIndex;

    SceneGeneration generation_ = 0;
};


}


namespace std
{


template<>
struct hash<ECS::SceneHandle>
{
    [[nodiscard]]
    auto operator()(
        ECS::SceneHandle handle
    ) const noexcept
        -> std::size_t
    {
        const auto index =
            std::hash<ECS::SceneIndex>{}(
                handle.index()
            );


        const auto generation =
            std::hash<ECS::SceneGeneration>{}(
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
