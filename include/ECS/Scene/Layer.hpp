#ifndef ECS_SCENE_LAYER_HPP
#define ECS_SCENE_LAYER_HPP

#include <cstdint>
#include <limits>

namespace ECS
{

using LayerID = std::uint32_t;

inline constexpr LayerID DefaultLayer = 0;

inline constexpr LayerID InvalidLayer = std::numeric_limits<LayerID>::max();

} // namespace ECS

#endif // ECS_SCENE_LAYER_HPP
