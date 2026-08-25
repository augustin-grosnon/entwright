#pragma once

#include <type_traits>


namespace ECS
{


template<typename T>
concept Component =
    std::is_object_v<T> &&
    std::is_destructible_v<T> &&
    std::is_move_constructible_v<T> &&
    std::is_move_assignable_v<T>;


}
