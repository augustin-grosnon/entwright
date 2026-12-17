#ifndef COMPONENTS_POSE_HPP
#define COMPONENTS_POSE_HPP

#include <raylib.h>

namespace ArenaSurvival
{

struct Pose
{
    Vector2 position{};

    float angle = 0.0F;
};

} // namespace ArenaSurvival

#endif // COMPONENTS_POSE_HPP
