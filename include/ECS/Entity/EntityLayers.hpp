#pragma once

#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Layer.hpp"

#include <unordered_map>


namespace ECS
{


class EntityLayers
{
public:

    auto set(
        Entity entity,
        LayerID layer
    ) -> void;


    auto remove(
        Entity entity
    ) -> void;


    [[nodiscard]]
    auto get(
        Entity entity
    ) const -> LayerID;


private:

    std::unordered_map<
        Entity,
        LayerID
    > layers_;
};


}
