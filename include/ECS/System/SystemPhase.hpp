#pragma once


#include <cstdint>


namespace ECS
{


enum class SystemPhase : std::uint8_t
{
    Input,

    Simulation,

    Gameplay,

    Presentation,

    Cleanup
};


}
