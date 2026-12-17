#ifndef ECS_CORE_ERROR_HPP
#define ECS_CORE_ERROR_HPP

#include <type_traits>

namespace ECS
{

template <typename T>
concept Error = std::is_object_v<T>;

}

#endif // ECS_CORE_ERROR_HPP
