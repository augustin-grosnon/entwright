#include "ECS/World.hpp"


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


    auto entity =
        world.create();


    world.add<Position>(
        entity,
        Position{
            .x = 0.0F,
            .y = 0.0F
        }
    );


    world.add<Velocity>(
        entity,
        Velocity{
            .x = 1.0F,
            .y = 1.0F
        }
    );


    auto query =
        world.query<
            Position,
            Velocity
        >()
        .build();


    for (auto [position, velocity] : query)
    {
        position.x += velocity.x;
        position.y += velocity.y;
    }


    return 0;
}
