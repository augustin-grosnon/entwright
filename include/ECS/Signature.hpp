#pragma once

#include <bitset>


namespace ECS
{


constexpr std::size_t MaxComponents = 256;


using ComponentMask =
    std::bitset<MaxComponents>;


}
