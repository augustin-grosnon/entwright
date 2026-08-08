#pragma once

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"

#include <vector>


namespace ECS
{


class EntitySignatures
{
public:

    auto add(
        Entity entity,
        TypeID type
    ) -> void;


    auto remove(
        Entity entity,
        TypeID type
    ) -> void;


    [[nodiscard]]
    auto has(
        Entity entity,
        TypeID type
    ) const -> bool;


    [[nodiscard]]
    auto get(
        Entity entity
    ) const -> const ComponentMask&;


    auto remove(
        Entity entity
    ) -> void;


private:

    auto ensureSize(
        Entity entity
    ) -> void;


    std::vector<ComponentMask> signatures_;
};


}
