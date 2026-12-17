#ifndef RESOURCES_RUN_HPP
#define RESOURCES_RUN_HPP

#include <cstdint>

namespace ArenaSurvival
{

enum class RunState : std::uint8_t
{
    Fighting,
    Upgrading,
    Over
};

struct Run
{
    RunState state = RunState::Fighting;

    float elapsed = 0.0F;

    int kills = 0;

    int coins = 0;

    int upgradeCost = 5;
};

} // namespace ArenaSurvival

#endif // RESOURCES_RUN_HPP
