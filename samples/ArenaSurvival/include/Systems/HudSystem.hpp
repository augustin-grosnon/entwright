#ifndef SYSTEMS_HUDSYSTEM_HPP
#define SYSTEMS_HUDSYSTEM_HPP

#include "ECS/System/SystemContext.hpp"

namespace ArenaSurvival
{

struct HudSystem
{
    auto operator()(ECS::SystemContext& context) -> void;
};

} // namespace ArenaSurvival

#endif // SYSTEMS_HUDSYSTEM_HPP
