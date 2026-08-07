#pragma once

#include "Core/Types.hpp"

#include <compare>


namespace ECS
{


struct Entity
{
    EntityID id = 0;

    Generation generation = 0;


    constexpr bool isNull() const
    {
        return id == 0;
    }


    static constexpr Entity null()
    {
        return {};
    }


    auto operator<=>(const Entity&) const -> std::strong_ordering = default;
};


}
