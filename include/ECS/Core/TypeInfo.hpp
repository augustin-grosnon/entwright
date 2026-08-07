#pragma once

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


}
