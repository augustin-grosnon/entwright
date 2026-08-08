#pragma once

#include "ECS/Core/Types.hpp"

#include <compare>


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
