#pragma once

#include "ECS/Scene/Layer.hpp"

#include <cassert>
#include <cstddef>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>


namespace ECS
{


class LayerManager
{
private:

    struct LayerEntry
    {
        LayerID id = InvalidLayer;

        std::string name;
    };


public:

    LayerManager();


    LayerManager(
        const LayerManager&
    ) = delete;


    LayerManager(
        LayerManager&&
    ) noexcept = default;


    auto operator=(
        const LayerManager&
    ) -> LayerManager& = delete;


    auto operator=(
        LayerManager&&
    ) noexcept -> LayerManager& = default;


    ~LayerManager() = default;


    [[nodiscard]]
    auto create(
        std::string name
    ) -> LayerID;


    [[nodiscard]]
    auto isValid(
        LayerID layer
    ) const -> bool;


    [[nodiscard]]
    auto find(
        std::string_view name
    ) const -> LayerID;


    [[nodiscard]]
    auto name(
        LayerID layer
    ) const -> std::string_view;


    [[nodiscard]]
    auto size() const
        -> std::size_t;


private:

    std::vector<LayerEntry> layers_;

    std::unordered_map<
        std::string,
        LayerID
    > idsByName_;
};


}
