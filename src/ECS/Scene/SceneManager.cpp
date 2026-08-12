#include "ECS/Scene/SceneManager.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Scene/Scene.hpp"
#include "ECS/Scene/SceneHandle.hpp"
#include "ECS/Scene/SceneState.hpp"

#include <cassert>
#include <cstddef>
#include <optional>
#include <vector>


namespace ECS
{


auto SceneManager::create()
    -> SceneHandle
{
    const auto index =
        acquireSlot();


    auto& entry =
        scenes_[index];


    entry.scene =
        Scene{
            SceneHandle{
                index,
                entry.generation
            }
        };


    return entry.scene.handle();
}


auto SceneManager::isValid(
    SceneHandle scene
) const -> bool
{
    if (!scene.valid())
    {
        return false;
    }


    if (
        scene.index()
        >=
        scenes_.size()
    )
    {
        return false;
    }


    const auto& entry =
        scenes_[scene.index()];


    return
        entry.scene.handle().valid()
        &&
        entry.generation ==
            scene.generation();
}


auto SceneManager::get(
    SceneHandle scene
) -> Scene&
{
    assert(
        isValid(scene)
        &&
        "Requested scene handle is invalid"
    );


    return scenes_[scene.index()].scene;
}


auto SceneManager::get(
    SceneHandle scene
) const -> const Scene&
{
    assert(
        isValid(scene)
        &&
        "Requested scene handle is invalid"
    );


    return scenes_[scene.index()].scene;
}


auto SceneManager::activate(
    SceneHandle scene
) -> void
{
    if (!isValid(scene))
    {
        return;
    }


    scenes_[scene.index()]
        .scene.state_ =
        SceneState::Active;
}


auto SceneManager::pause(
    SceneHandle scene
) -> void
{
    if (!isValid(scene))
    {
        return;
    }


    scenes_[scene.index()]
        .scene.state_ =
        SceneState::Paused;
}


auto SceneManager::isActive(
    SceneHandle scene
) const -> bool
{
    if (!isValid(scene))
    {
        return false;
    }


    return scenes_[scene.index()]
        .scene.isActive();
}


auto SceneManager::assign(
    Entity entity,
    SceneHandle scene
) -> void
{
    if (!isValid(scene))
    {
        return;
    }


    const auto iterator =
        memberships_.find(
            entity
        );


    if (iterator != memberships_.end())
    {
        if (
            iterator->second.scene ==
            scene
        )
        {
            return;
        }


        removeFromScene(
            entity,
            iterator->second
        );
    }


    auto& sceneEntry =
        scenes_[scene.index()];


    const auto position =
        sceneEntry.scene.entities_.size();


    sceneEntry.scene.entities_.push_back(
        entity
    );


    memberships_[entity] =
        EntityMembership{
            .scene = scene,
            .position = position
        };
}


auto SceneManager::remove(
    Entity entity
) -> void
{
    const auto iterator =
        memberships_.find(
            entity
        );


    if (iterator == memberships_.end())
    {
        return;
    }


    removeFromScene(
        entity,
        iterator->second
    );
}


auto SceneManager::scene(
    Entity entity
) const -> std::optional<SceneHandle>
{
    const auto iterator =
        memberships_.find(
            entity
        );


    if (iterator == memberships_.end())
    {
        return std::nullopt;
    }


    return iterator->second.scene;
}


auto SceneManager::entities(
    SceneHandle scene
) const -> const std::vector<Entity>&
{
    assert(
        isValid(scene)
        &&
        "Requested scene handle is invalid"
    );


    return scenes_[scene.index()]
        .scene.entities_;
}


auto SceneManager::size() const
    -> std::size_t
{
    std::size_t count = 0;


    for (const auto& entry : scenes_)
    {
        if (entry.scene.handle().valid())
        {
            ++count;
        }
    }


    return count;
}


auto SceneManager::acquireSlot()
    -> SceneIndex
{
    if (!freeSlots_.empty())
    {
        const auto index =
            freeSlots_.back();


        freeSlots_.pop_back();


        return index;
    }


    const auto index =
        static_cast<SceneIndex>(
            scenes_.size()
        );


    scenes_.emplace_back();


    return index;
}


auto SceneManager::removeFromScene(
    Entity entity,
    EntityMembership membership
) -> void
{
    auto& scene =
        scenes_[membership.scene.index()]
            .scene;


    const auto lastPosition =
        scene.entities_.size() - 1;


    if (
        membership.position
        !=
        lastPosition
    )
    {
        const auto movedEntity =
            scene.entities_.back();


        scene.entities_[membership.position] =
            movedEntity;


        memberships_[movedEntity].position =
            membership.position;
    }


    scene.entities_.pop_back();

    memberships_.erase(
        entity
    );
}


}
