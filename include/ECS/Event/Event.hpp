#ifndef ECS_EVENT_EVENT_HPP
#define ECS_EVENT_EVENT_HPP

#include <type_traits>

namespace ECS
{

template <typename T>
concept Event = std::is_object_v<T>;

}

#endif // ECS_EVENT_EVENT_HPP
