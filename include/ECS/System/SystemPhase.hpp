#ifndef ECS_SYSTEM_SYSTEMPHASE_HPP
#define ECS_SYSTEM_SYSTEMPHASE_HPP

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

#endif // ECS_SYSTEM_SYSTEMPHASE_HPP
