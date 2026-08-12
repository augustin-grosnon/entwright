#pragma once

#include <type_traits>


namespace ECS
{


template<typename T>
concept Error =
    std::is_object_v<T>;


}
