#ifndef ECS_CORE_TYPES_HPP
#define ECS_CORE_TYPES_HPP

#include <cstdint>

namespace ECS
{

using EntityID = std::uint32_t;

using Generation = std::uint32_t;

using SystemID = std::uint32_t;

using EventID = std::uint32_t;

} // namespace ECS

#endif // ECS_CORE_TYPES_HPP
