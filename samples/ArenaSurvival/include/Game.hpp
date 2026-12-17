#ifndef GAME_HPP
#define GAME_HPP

#include "ECS/World/World.hpp"

namespace ArenaSurvival
{

class Game
{
public:

    Game();

    auto update(float deltaTime) -> void;

    [[nodiscard]]
    auto isOver() const -> bool;

private:

    auto createPlayer() -> void;

    auto registerSystems() -> void;

    ECS::World world_;
};

} // namespace ArenaSurvival

#endif // GAME_HPP
