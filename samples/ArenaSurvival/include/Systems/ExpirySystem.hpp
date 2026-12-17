#ifndef SYSTEMS_EXPIRYSYSTEM_HPP
#define SYSTEMS_EXPIRYSYSTEM_HPP

#include "Components/Lifetime.hpp"
#include "Components/Recovery.hpp"
#include "ECS/System/SystemContext.hpp"

namespace ArenaSurvival
{

struct ExpirySystem
{
    auto operator()(
        ECS::SystemContext& context
    ) -> void
    {
        for (auto [entity, lifetime] : context.query<Lifetime>().includeEntity().build())
        {
            lifetime.remaining -= context.deltaTime();

            if (lifetime.remaining <= 0.0F)
            {
                context.commands().destroy(entity);
            }
        }

        for (auto [entity, recovery] : context.query<Recovery>().includeEntity().build())
        {
            recovery.remaining -= context.deltaTime();

            if (recovery.remaining <= 0.0F)
            {
                context.commands().remove<Recovery>(entity);
            }
        }
    }
};

} // namespace ArenaSurvival

#endif // SYSTEMS_EXPIRYSYSTEM_HPP
