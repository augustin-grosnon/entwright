#pragma once

#include <type_traits>


namespace ECS
{

template<typename T>
concept Enum =
    std::is_enum_v<T>;


template<typename T>
concept TriviallyCopyable =
    std::is_trivially_copyable_v<T>;


template<typename T>
concept ObjectType =
    std::is_object_v<T>;

}
