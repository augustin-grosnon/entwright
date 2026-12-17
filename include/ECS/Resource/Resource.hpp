#ifndef ECS_RESOURCE_RESOURCE_HPP
#define ECS_RESOURCE_RESOURCE_HPP

#include <type_traits>

namespace ECS
{

template <typename T>
concept Resource = std::is_object_v<T>;

}

#endif // ECS_RESOURCE_RESOURCE_HPP
