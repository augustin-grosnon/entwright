#ifndef SYSTEMS_SPAWNSYSTEM_HPP
#define SYSTEMS_SPAWNSYSTEM_HPP

#include "ECS/System/SystemContext.hpp"
#include "Prefabs.hpp"
#include "Resources/Arena.hpp"
#include "Resources/Random.hpp"
#include "Resources/Run.hpp"

#include <algorithm>
#include <raylib.h>

namespace ArenaSurvival
{

class SpawnSystem
{
public:

    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        timer_ -= context.deltaTime();

        if (timer_ > 0.0F)
        {
            return;
        }

        const auto elapsed = context.resource<Run>().elapsed;

        timer_ = std::max(0.15F, 1.0F - (elapsed * 0.007F));

        auto& random = context.resource<Random>();

        spawnEnemy(context, pickEnemy(random, elapsed), pickPosition(random));
    }

private:

    static auto pickEnemy(
        Random& random, float elapsed
    ) -> EnemyKind
    {
        const auto roll = random.between(0.0F, 1.0F);

        if (elapsed > 45.0F && roll < 0.1F)
        {
            return EnemyKind::Bull;
        }

        if (elapsed > 15.0F && roll < 0.45F)
        {
            return EnemyKind::Wolf;
        }

        return EnemyKind::Boar;
    }

    static auto pickPosition(
        Random& random
    ) -> Vector2
    {
        constexpr auto floor = Arena::floor;

        const auto x = random.between(floor.x, floor.x + floor.width);

        const auto y = random.between(floor.y, floor.y + floor.height);

        switch (static_cast<int>(random.between(0.0F, 4.0F)))
        {
        case 0:
            return {.x = floor.x, .y = y};

        case 1:
            return {.x = floor.x + floor.width, .y = y};

        case 2:
            return {.x = x, .y = floor.y};

        default:
            return {.x = x, .y = floor.y + floor.height};
        }
    }

    float timer_ = 0.0F;
};

} // namespace ArenaSurvival

#endif // SYSTEMS_SPAWNSYSTEM_HPP
