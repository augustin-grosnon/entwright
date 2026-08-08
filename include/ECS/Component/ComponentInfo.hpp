#pragma once

#include "ECS/Core/Types.hpp"
#include "ECS/Component/Component.hpp"

#include <cstddef>
#include <string_view>


namespace ECS
{


struct ComponentInfo
{
    ComponentID id;

    std::string_view name;

    std::size_t size;

    std::size_t alignment;
};


template<typename T>
auto makeComponentInfo() -> ComponentInfo
{
    return
    {
        .id = ComponentTraits<T>::id(),

        .name = ComponentTraits<T>::name(),

        .size = sizeof(T),

        .alignment = alignof(T)
    };
}


}
