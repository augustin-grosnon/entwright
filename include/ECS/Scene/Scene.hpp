#ifndef ECS_SCENE_SCENE_HPP
#define ECS_SCENE_SCENE_HPP

#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/Scene/SceneState.hpp"

#include <cstddef>
#include <vector>

namespace ECS
{

class SceneManager;

class Scene
{
public:

    Scene() = default;

    explicit Scene(
        SceneHandle handle
    )
        : handle_(handle)
    {
    }

    [[nodiscard]]
    auto handle() const -> SceneHandle
    {
        return handle_;
    }

    [[nodiscard]]
    auto state() const -> SceneState
    {
        return state_;
    }

    [[nodiscard]]
    auto isActive() const -> bool
    {
        return state_ == SceneState::Active;
    }

    [[nodiscard]]
    auto isPaused() const -> bool
    {
        return state_ == SceneState::Paused;
    }

    [[nodiscard]]
    auto entities() const -> const std::vector<Entity>&
    {
        return entities_;
    }

    [[nodiscard]]
    auto size() const -> std::size_t
    {
        return entities_.size();
    }

private:

    friend class SceneManager;

    SceneHandle handle_;

    SceneState state_ = SceneState::Active;

    std::vector<Entity> entities_;
};

} // namespace ECS

// ! check how a scene handles "entity destroyed" events

#endif // ECS_SCENE_SCENE_HPP
