#ifndef ECS_ASSET_ASSET_HPP
#define ECS_ASSET_ASSET_HPP

#include <type_traits>

namespace ECS
{

template <typename T>
concept Asset = std::is_object_v<T>;

}

#endif // ECS_ASSET_ASSET_HPP
