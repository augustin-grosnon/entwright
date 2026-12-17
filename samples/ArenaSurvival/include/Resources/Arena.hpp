#ifndef RESOURCES_ARENA_HPP
#define RESOURCES_ARENA_HPP

#include <raylib.h>

namespace ArenaSurvival
{

struct Arena
{
    static constexpr int width = 1280;

    static constexpr int height = 720;

    static constexpr Rectangle floor{.x = 32.0F, .y = 64.0F, .width = 1216.0F, .height = 624.0F};

    static constexpr Vector2 center{
        .x = floor.x + (floor.width / 2.0F), .y = floor.y + (floor.height / 2.0F)};
};

} // namespace ArenaSurvival

#endif // RESOURCES_ARENA_HPP
