#ifndef ECS_SCENE_SCENESTATE_HPP
#define ECS_SCENE_SCENESTATE_HPP

#include <cstdint>

namespace ECS
{

enum class SceneState : std::uint8_t
{
    Active,

    Paused
};

}

#endif // ECS_SCENE_SCENESTATE_HPP
