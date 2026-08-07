#pragma once

#include <cstddef>
#include <cstdint>


namespace ECS
{

using Byte = std::byte;

using EntityID = std::uint32_t;

using Generation = std::uint32_t;

using ComponentID = std::uint32_t;

using SystemID = std::uint32_t;

using ResourceID = std::uint32_t;

using AssetID = std::uint64_t;

using EventID = std::uint32_t;

using TypeID = std::uint32_t;

}
