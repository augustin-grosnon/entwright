#ifndef PREFABS_HPP
#define PREFABS_HPP

#include "ECS/Entity/Entity.hpp"
#include "ECS/System/SystemContext.hpp"

#include <cstdint>
#include <raylib.h>

namespace ArenaSurvival
{

enum class EnemyKind : std::uint8_t
{
    Boar,
    Wolf,
    Bull
};

auto spawnEnemy(ECS::SystemContext& context, EnemyKind kind, Vector2 position) -> void;

auto spawnJavelin(ECS::SystemContext& context, Vector2 position, Vector2 direction) -> void;

auto spawnBlade(ECS::SystemContext& context, ECS::Entity owner) -> void;

auto spawnCoin(ECS::SystemContext& context, Vector2 position) -> void;

auto spawnNumber(ECS::SystemContext& context, Vector2 position, int value, Color color) -> void;

} // namespace ArenaSurvival

#endif // PREFABS_HPP
