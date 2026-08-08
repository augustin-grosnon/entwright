#include "ECS/World.hpp"
#include "ECS/Command/CommandBuffer.hpp"

#include <cassert>


struct Position
{
    float x;
    float y;
};


struct Velocity
{
    float x;
    float y;
};


auto main() -> int
{
    ECS::World world;

    const auto entity =
        world.create();


    assert(
        !world.has<Position>(entity)
    );


    world.commands().add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );


    assert(
        !world.has<Position>(entity)
    );


    world.commit();


    assert(
        world.has<Position>(entity)
    );


    const auto& position =
        world.get<Position>(entity);


    assert(
        position.x == 10.0F
    );


    assert(
        position.y == 20.0F
    );


    world.commands().add(
        entity,
        Velocity{
            .x = 1.0F,
            .y = 2.0F
        }
    );


    world.commands().remove<Position>(
        entity
    );


    assert(
        !world.has<Velocity>(entity)
    );


    assert(
        world.has<Position>(entity)
    );


    world.commit();


    assert(
        world.has<Velocity>(entity)
    );


    assert(
        !world.has<Position>(entity)
    );


    world.commands().destroy(entity);


    assert(
        world.isValid(entity)
    );


    world.commit();


    assert(
        !world.isValid(entity)
    );


    return 0;
}
