#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <algorithm>
#include <cstddef>


namespace ECS
{


auto Scheduler::run(
    SystemContext& context
) -> void
{
    std::ranges::stable_sort(
        systems_,
        [](
            const auto& left,
            const auto& right
        )
        -> auto
        {
            return static_cast<int>(
                       left->phase
                   )
                <
                   static_cast<int>(
                       right->phase
                   );
        }
    );


    SystemPhase currentPhase =
        SystemPhase::Input;


    bool hasPhase = false;


    for (auto& system : systems_)
    {
        if (!system->enabled)
        {
            continue;
        }


        if (
            !hasPhase
            ||
            system->phase != currentPhase
        )
        {
            currentPhase =
                system->phase;

            hasPhase = true;

            context.setPhase(
                currentPhase
            );
        }


        system->execute(
            context
        );
    }
}


auto Scheduler::size() const
    -> std::size_t
{
    return systems_.size();
}


}
