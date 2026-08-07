#pragma once

#include "ECS/ComponentManager.hpp"
#include "ECS/Entity.hpp"
#include "ECS/EntityManager.hpp"
#include "ECS/EntitySignatures.hpp"


namespace ECS
{


class World
{
public:

    World();

    auto createEntity() -> Entity;


    void destroyEntity(
        Entity entity
    );


    auto isValid(
        Entity entity
    ) const -> bool;


    auto components() -> ComponentManager&;


    auto components() const -> const ComponentManager&;


private:

    EntityManager entities_;

    EntitySignatures signatures_;

    ComponentManager components_;
};


}
