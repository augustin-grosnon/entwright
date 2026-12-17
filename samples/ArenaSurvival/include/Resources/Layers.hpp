#ifndef RESOURCES_LAYERS_HPP
#define RESOURCES_LAYERS_HPP

#include "ECS/Scene/Layer.hpp"

namespace ArenaSurvival
{

struct Layers
{
    ECS::LayerID ground = ECS::DefaultLayer;

    ECS::LayerID air = ECS::DefaultLayer;
};

} // namespace ArenaSurvival

#endif // RESOURCES_LAYERS_HPP
