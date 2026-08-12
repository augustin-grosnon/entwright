#include "ECS/Scene/LayerManager.hpp"
#include "ECS/Scene/Layer.hpp"

#include <cassert>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>


namespace ECS
{


LayerManager::LayerManager()
{
    layers_.push_back(
        LayerEntry{
            .id = DefaultLayer,
            .name = "Default"
        }
    );


    idsByName_.emplace(
        "Default",
        DefaultLayer
    );
}


auto LayerManager::create(
    std::string name
) -> LayerID
{
    assert(
        !name.empty()
        &&
        "Layer name cannot be empty"
    );


    assert(
        !idsByName_.contains(name)
        &&
        "Layer name is already registered"
    );


    if (
        name.empty()
        ||
        idsByName_.contains(name)
    )
    {
        return InvalidLayer;
    }


    const auto id =
        static_cast<LayerID>(
            layers_.size()
        );


    layers_.push_back(
        LayerEntry{
            .id = id,
            .name = std::move(name)
        }
    );


    idsByName_.emplace(
        layers_.back().name,
        id
    );


    return id;
}


auto LayerManager::isValid(
    LayerID layer
) const -> bool
{
    return
        layer != InvalidLayer
        &&
        layer < layers_.size();
}


auto LayerManager::find(
    std::string_view name
) const -> LayerID
{
    const auto iterator =
        idsByName_.find(
            std::string(name)
        );


    if (iterator == idsByName_.end())
    {
        return InvalidLayer;
    }


    return iterator->second;
}


auto LayerManager::name(
    LayerID layer
) const -> std::string_view
{
    assert(
        isValid(layer)
        &&
        "Requested layer is invalid"
    );


    return layers_[layer].name;
}


auto LayerManager::size() const
    -> std::size_t
{
    return layers_.size();
}


}
