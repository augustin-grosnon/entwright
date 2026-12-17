#ifndef ECS_SYSTEM_SYSTEM_HPP
#define ECS_SYSTEM_SYSTEM_HPP

#include "ECS/System/SystemContext.hpp"

namespace ECS
{

template <typename T>
concept System = requires(T system, SystemContext& context) { system(context); };

// template<typename T>
// concept ConfiguredSystem =
//     System<T>
//     &&
//     requires(typename T::Config config)
//     {
//         T(config);
//     };

} // namespace ECS

#endif // ECS_SYSTEM_SYSTEM_HPP
