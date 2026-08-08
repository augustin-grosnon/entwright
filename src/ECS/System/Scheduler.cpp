#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <algorithm>
#include <cstddef>


namespace ECS
{


auto Scheduler::Registration::at(
    SystemPhase phase
) -> Registration&
{
    auto* system =
        scheduler_.find(
            id_
        );


    if (system == nullptr)
    {
        return *this;
    }


    system->phase = phase;

    return *this;
}


auto Scheduler::run(
    SystemContext& context,
    SystemPhase phase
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


    context.setPhase(
        phase
    );


    for (auto& system : systems_)
    {
        if (!system->enabled)
        {
            continue;
        }


        if (system->phase != phase)
        {
            continue;
        }


        system->execute(
            context
        );
    }
}


auto Scheduler::find(
    SystemID id
) -> SystemEntry*
{
    const auto iterator =
        lookup_.find(id);


    if (iterator == lookup_.end())
    {
        return nullptr;
    }


    return iterator->second;
}


auto Scheduler::size() const
    -> std::size_t
{
    return systems_.size();
}


}
