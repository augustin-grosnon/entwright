#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntityLayers.hpp"
#include "ECS/Scene/Layer.hpp"


namespace ECS
{


auto EntityLayers::set(
    Entity entity,
    LayerID layer
) -> void
{
    layers_[entity] =
        layer;
}


auto EntityLayers::remove(
    Entity entity
) -> void
{
    layers_.erase(
        entity
    );
}


auto EntityLayers::get(
    Entity entity
) const -> LayerID
{
    const auto iterator =
        layers_.find(
            entity
        );


    if (iterator == layers_.end())
    {
        return DefaultLayer;
    }


    return iterator->second;
}


}
