#ifndef SYSTEMS_RENDERSYSTEM_HPP
#define SYSTEMS_RENDERSYSTEM_HPP

#include "ECS/System/SystemContext.hpp"

namespace ArenaSurvival
{

struct RenderSystem
{
    auto operator()(ECS::SystemContext& context) -> void;
};

} // namespace ArenaSurvival

#endif // SYSTEMS_RENDERSYSTEM_HPP
