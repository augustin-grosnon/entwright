#ifndef ECS_CORE_TYPEINFO_HPP
#define ECS_CORE_TYPEINFO_HPP

#include "ECS/Core/TypeID.hpp"

#include <cstddef>
#include <string_view>

namespace ECS
{

struct TypeInfo
{
    TypeID id;

    std::string_view name;

    std::size_t size;

    std::size_t alignment;
};

} // namespace ECS

#endif // ECS_CORE_TYPEINFO_HPP
