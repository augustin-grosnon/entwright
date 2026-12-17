#ifndef DRAWING_HPP
#define DRAWING_HPP

#include "Components/Pose.hpp"
#include "Components/Sprite.hpp"

#include <raylib.h>

namespace ArenaSurvival
{

namespace Palette
{

inline constexpr Color Sand{.r = 222, .g = 196, .b = 150, .a = 255};

inline constexpr Color SandLine{.r = 211, .g = 183, .b = 136, .a = 255};

inline constexpr Color Stone{.r = 92, .g = 82, .b = 74, .a = 255};

inline constexpr Color StoneJoint{.r = 70, .g = 62, .b = 56, .a = 255};

inline constexpr Color Ivory{.r = 244, .g = 236, .b = 216, .a = 255};

inline constexpr Color Hero{.r = 46, .g = 94, .b = 158, .a = 255};

inline constexpr Color Danger{.r = 178, .g = 44, .b = 36, .a = 255};

inline constexpr Color Coin{.r = 236, .g = 180, .b = 40, .a = 255};

inline constexpr Color Steel{.r = 196, .g = 204, .b = 212, .a = 255};

} // namespace Palette

auto drawSprite(Sprite sprite, const Pose& pose, bool flashing = false) -> void;

auto drawCentered(const char* text, Vector2 center, int size, Color color) -> void;

} // namespace ArenaSurvival

#endif // DRAWING_HPP
