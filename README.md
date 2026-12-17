# ECS Game Engine

An Entity Component System library in C++23, written from scratch with no runtime dependency. It is the core of a game engine in progress. Rendering and input are left to the application.

## Features

- **Entities**: ids with a generation, so a stale handle is detected.
- **Components**: any movable type. Each type lives in its own sparse set, with a paged sparse array and contiguous data.
- **Queries**: required, optional and excluded components, plus filters on layer, scene and parent. `includeEntity()` adds the entity to each result, and queries work with `std::ranges`.
- **Systems**: any callable taking a `SystemContext&`, run in five phases and ordered with `before` and `after`.
- **Entity handles**: `World::getEntityRef` edits one entity through chained calls. It applies changes immediately, so systems use commands instead.
- **Commands**: changes to entities recorded while systems run, then applied at the end of the phase.
- **Also**: resources, events, assets, scenes, layers and parent/child relationships.

## Example

```cpp
#include "ECS/System/Scheduler.hpp"
#include "ECS/World/World.hpp"

#include <iostream>

struct Position { float x = 0.0F; };
struct Velocity { float x = 0.0F; };
struct Frozen {};

struct MovementSystem
{
    auto operator()(ECS::SystemContext& context) -> void
    {
        auto query = context.query<Position, Velocity>()
            .exclude<Frozen>()
            .build();

        for (auto [position, velocity] : query)
        {
            position.x += velocity.x * context.deltaTime();
        }
    }
};

auto main() -> int
{
    ECS::World world;

    const auto player = world.create();
    world.add(player, Position{});
    world.add(player, Velocity{.x = 2.0F});

    world.scheduler().add<MovementSystem>().at(ECS::SystemPhase::Simulation);

    world.update(0.5F);

    std::cout << world.get<Position>(player).x << '\n';
}
```

This prints `1`.

## Sample game

![Arena Survival](docs/arena-survival.png)

`ArenaSurvival` is a small survival game. Move with WASD or the arrows, choose upgrades with 1, 2 and 3.

Each rule is one short system in [samples/ArenaSurvival/include/Systems](samples/ArenaSurvival/include/Systems).

## Build

Requires CMake 3.25 and a C++23 compiler.

| Command | Result |
| --- | --- |
| `./scripts/release.sh` | Builds the library |
| `./scripts/test.sh` | Builds and runs the tests |
| `./scripts/samples/run_ArenaSurvival.sh` | Builds and runs the sample game |
| `./scripts/fix.sh` | Fixes lint findings and formatting |
| `./scripts/check.sh` | Checks formatting and lint, then runs the tests |

GoogleTest and raylib are downloaded when they are not installed. Only the tests and the sample use them. `fix.sh` and `check.sh` need clang-format and clang-tidy 22.

To use the library in a CMake project:

```cmake
add_subdirectory(Cpp_Game_Engine)
target_link_libraries(my_game PRIVATE ECSGameEngine)
```

## How it works

**A frame.** `World::update` runs the phases in order: `Input`, `Simulation`, `Gameplay`, `Presentation`, `Cleanup`. A system with no phase runs in `Gameplay`, and adding the same system type twice keeps the first one. Recorded commands are applied after each phase, so they never disturb a running query. Events are cleared at the end of the frame.

**A query.** The query definition is a set of component masks and filters, used as the key of a cache of query plans. At execution, the smallest storage among the required components drives the iteration, and the plan filters its entities by signature.

**A storage.** The sparse array maps an entity id to an index in the dense arrays. It is split into pages of 4096 entries, allocated on first use. Removal swaps with the last element to keep the data contiguous.

## Limits

- Systems run on a single thread.
- At most 256 component types.
- The API is not stable yet. See the [roadmap](ROADMAP.md).

## License

[MIT](LICENSE)
