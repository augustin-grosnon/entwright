#include "Game.hpp"
#include "Resources/Arena.hpp"

#include <algorithm>
#include <cstdio>
#include <exception>
#include <memory>
#include <raylib.h>

namespace
{

auto run() -> void
{
    constexpr auto longestFrame = 1.0F / 30.0F;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);

    InitWindow(ArenaSurvival::Arena::width, ArenaSurvival::Arena::height, "Arena Survival");

    auto game = std::make_unique<ArenaSurvival::Game>();

    while (!WindowShouldClose())
    {
        if (game->isOver() && IsKeyPressed(KEY_ENTER))
        {
            game = std::make_unique<ArenaSurvival::Game>();
        }

        BeginDrawing();

        game->update(std::min(GetFrameTime(), longestFrame));

        EndDrawing();
    }

    CloseWindow();
}

} // namespace

auto main() -> int
{
    try
    {
        run();
    }
    catch (const std::exception& exception)
    {
        static_cast<void>(std::fputs(exception.what(), stderr));

        return 1;
    }

    return 0;
}
