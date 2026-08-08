#pragma once

#include "ECS/Core/ComponentMask.hpp"

#include <cstddef>
#include <functional>


namespace ECS
{


struct QueryDefinition
{
    ComponentMask required;

    ComponentMask excluded;


    [[nodiscard]]
    auto operator==(
        const QueryDefinition&
    ) const -> bool = default;
};


}


namespace std
{


template<>
struct hash<ECS::QueryDefinition>
{
    [[nodiscard]]
    auto operator()(
        const ECS::QueryDefinition& definition
    ) const noexcept
        -> std::size_t
    {
        const auto required =
            std::hash<ECS::ComponentMask>{}(
                definition.required
            );


        const auto excluded =
            std::hash<ECS::ComponentMask>{}(
                definition.excluded
            );


        return required
            ^ (
                excluded
                + 0x9e3779b9
                + (required << 6)
                + (required >> 2)
            );
    }
};


}
