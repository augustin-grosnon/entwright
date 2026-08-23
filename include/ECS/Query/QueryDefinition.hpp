#pragma once

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <type_traits>


namespace ECS
{


enum class QueryRelationshipFilter : std::uint8_t
{
    None,
    WithParent,
    WithoutParent,
    WithChildren,
    OnlyChildOf
};


struct QueryDefinition
{
    ComponentMask required;

    ComponentMask excluded;

    ComponentMask optional;

    std::optional<LayerID> layer;

    std::optional<SceneHandle> scene;

    QueryRelationshipFilter relationship =
        QueryRelationshipFilter::None;

    std::optional<Entity> parent;


    [[nodiscard]]
    auto operator==(
        const QueryDefinition&
    ) const -> bool = default;


    [[nodiscard]]
    auto isValid() const -> bool
    {
        if (
            relationship ==
            QueryRelationshipFilter::OnlyChildOf
        )
        {
            return parent.has_value();
        }

        return !parent.has_value();
    }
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


        const auto optional =
            std::hash<ECS::ComponentMask>{}(
                definition.optional
            );


        auto result =
            required
            ^ (
                excluded
                + 0x9e3779b9
                + (required << 6)
                + (required >> 2)
            );


        result ^=
            optional
            + 0x9e3779b9
            + (result << 6)
            + (result >> 2);


        if (definition.layer.has_value())
        {
            const auto layer =
                std::hash<ECS::LayerID>{}(
                    *definition.layer
                );


            result ^=
                layer
                + 0x9e3779b9
                + (result << 6)
                + (result >> 2);
        }


        if (definition.scene.has_value())
        {
            const auto scene =
                std::hash<ECS::SceneHandle>{}(
                    *definition.scene
                );


            result ^=
                scene
                + 0x9e3779b9
                + (result << 6)
                + (result >> 2);
        }


        const auto relationship =
            std::hash<std::underlying_type_t<
                ECS::QueryRelationshipFilter
            >>{}(
                static_cast<
                    std::underlying_type_t<
                        ECS::QueryRelationshipFilter
                    >
                >(
                    definition.relationship
                )
            );


        result ^=
            relationship
            + 0x9e3779b9
            + (result << 6)
            + (result >> 2);


        if (definition.parent.has_value())
        {
            const auto parent =
                std::hash<ECS::Entity>{}(
                    *definition.parent
                );


            result ^=
                parent
                + 0x9e3779b9
                + (result << 6)
                + (result >> 2);
        }


        return result;
    }
};


}
