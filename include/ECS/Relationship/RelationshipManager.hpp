#pragma once

#include "ECS/Entity/Entity.hpp"

#include <optional>
#include <unordered_map>
#include <vector>


namespace ECS
{


class RelationshipManager
{
private:

    struct Relationship
    {
        std::optional<Entity> parent;

        std::vector<Entity> children;
    };


public:

    RelationshipManager() = default;


    RelationshipManager(
        const RelationshipManager&
    ) = delete;


    RelationshipManager(
        RelationshipManager&&
    ) noexcept = default;


    auto operator=(
        const RelationshipManager&
    ) -> RelationshipManager& = delete;


    auto operator=(
        RelationshipManager&&
    ) noexcept -> RelationshipManager& = default;


    ~RelationshipManager() = default;


    auto setParent(
        Entity child,
        Entity parent
    ) -> void;


    auto detach(
        Entity child
    ) -> void;


    auto remove(
        Entity entity
    ) -> void;


    [[nodiscard]]
    auto parent(
        Entity entity
    ) const -> std::optional<Entity>;


    [[nodiscard]]
    auto children(
        Entity entity
    ) const -> const std::vector<Entity>&;


    [[nodiscard]]
    auto hasParent(
        Entity entity
    ) const -> bool;


    [[nodiscard]]
    auto hasChildren(
        Entity entity
    ) const -> bool;


private:

    [[nodiscard]]
    auto wouldCreateCycle(
        Entity child,
        Entity parent
    ) const -> bool;


    auto removeChildReference(
        Entity parent,
        Entity child
    ) -> void;


    std::unordered_map<
        Entity,
        Relationship
    > relationships_;
};


}
