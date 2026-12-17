#ifndef EVENTS_DAMAGEEVENT_HPP
#define EVENTS_DAMAGEEVENT_HPP

#include "ECS/Entity/Entity.hpp"

namespace ArenaSurvival
{

struct DamageEvent
{
    ECS::Entity target;

    int amount = 0;
};

} // namespace ArenaSurvival

#endif // EVENTS_DAMAGEEVENT_HPP
