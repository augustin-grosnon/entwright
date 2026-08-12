#pragma once

#include "ECS/Core/Types.hpp"

#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>


namespace ECS
{


struct Entity
{
    EntityID id = 0;

    Generation generation = 0;


    [[nodiscard]]
    constexpr auto isNull() const -> bool
    {
        return id == 0;
    }


    static constexpr auto null() -> Entity
    {
        return {};
    }


    auto operator<=>(const Entity&) const -> std::strong_ordering = default;
};


}


namespace std
{


template<>
struct hash<ECS::Entity>
{
    [[nodiscard]]
    auto operator()(
        const ECS::Entity& entity
    ) const noexcept
        -> std::size_t
    {
        const auto id =
            std::hash<std::uint32_t>{}(
                entity.id
            );


        const auto generation =
            std::hash<std::uint32_t>{}(
                entity.generation
            );


        return id
            ^ (
                generation
                + 0x9e3779b9
                + (id << 6)
                + (id >> 2)
            );
    }
};


}
