#ifndef ECS_QUERY_QUERYDEFINITION_HPP
#define ECS_QUERY_QUERYDEFINITION_HPP

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>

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

    QueryRelationshipFilter relationship = QueryRelationshipFilter::None;

    std::optional<Entity> parent;

    [[nodiscard]]
    auto operator==(const QueryDefinition&) const -> bool = default;

    [[nodiscard]]
    auto isValid() const -> bool
    {
        if (relationship == QueryRelationshipFilter::OnlyChildOf)
        {
            return parent.has_value();
        }

        return !parent.has_value();
    }
};

} // namespace ECS

namespace std
{

template <> struct hash<ECS::QueryDefinition>
{
    [[nodiscard]]
    auto operator()(
        const ECS::QueryDefinition& definition
    ) const noexcept -> std::size_t
    {
        auto result = std::hash<ECS::ComponentMask>{}(definition.required);

        combine(result, definition.excluded);

        combine(result, definition.optional);

        combine(result, definition.layer);

        combine(result, definition.scene);

        combine(result, definition.relationship);

        combine(result, definition.parent);

        return result;
    }

private:

    template <typename T>
    static auto combine(
        std::size_t& seed, const T& value
    ) noexcept -> void
    {
        seed ^= std::hash<T>{}(value) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }
};

} // namespace std

#endif // ECS_QUERY_QUERYDEFINITION_HPP
