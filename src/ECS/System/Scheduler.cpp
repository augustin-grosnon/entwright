#include "ECS/System/Scheduler.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <unordered_map>
#include <vector>


namespace ECS
{


auto Scheduler::run(
    SystemContext& context,
    SystemPhase phase
) -> void
{
    if (scheduleDirty_)
    {
        rebuildSchedule();
    }


    context.setPhase(
        phase
    );


    for (auto* system : executionOrder_)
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


auto Scheduler::size() const
    -> std::size_t
{
    return systems_.size();
}


auto Scheduler::markDirty()
    -> void
{
    scheduleDirty_ = true;
}


auto Scheduler::rebuildSchedule()
    -> void
{
    executionOrder_.clear();


    buildPhaseSchedule(
        SystemPhase::Input,
        executionOrder_
    );


    buildPhaseSchedule(
        SystemPhase::Simulation,
        executionOrder_
    );


    buildPhaseSchedule(
        SystemPhase::Gameplay,
        executionOrder_
    );


    buildPhaseSchedule(
        SystemPhase::Presentation,
        executionOrder_
    );


    buildPhaseSchedule(
        SystemPhase::Cleanup,
        executionOrder_
    );


    scheduleDirty_ = false;
}


auto Scheduler::buildPhaseSchedule(
    SystemPhase phase,
    std::vector<SystemEntry*>& result
) -> void
{
    std::vector<SystemEntry*> phaseSystems;


    for (auto& system : systems_)
    {
        if (system->phase == phase)
        {
            phaseSystems.push_back(
                system.get()
            );
        }
    }


    if (phaseSystems.empty())
    {
        return;
    }


    std::unordered_map<
        SystemID,
        std::size_t
    > indegree;


    std::unordered_map<
        SystemID,
        std::vector<SystemID>
    > outgoing;


    for (auto* system : phaseSystems)
    {
        indegree.emplace(
            system->id,
            0
        );
    }


    for (auto* system : phaseSystems)
    {
        for (const auto dependency :
             system->dependencies)
        {
            auto* dependencySystem =
                find(
                    dependency
                );


            assert(
                dependencySystem != nullptr &&
                "Scheduler dependency system is not registered"
            );


            if (dependencySystem == nullptr)
            {
                continue;
            }


            assert(
                dependencySystem->phase == phase &&
                "Scheduler dependencies must use the same phase"
            );


            if (dependencySystem->phase != phase)
            {
                continue;
            }


            ++indegree[
                system->id
            ];


            outgoing[
                dependency
            ].push_back(
                system->id
            );
        }
    }


    std::vector<SystemEntry*> available;


    for (auto* system : phaseSystems)
    {
        if (
            indegree[system->id] == 0
        )
        {
            available.push_back(
                system
            );
        }
    }


    while (!available.empty())
    {
        auto iterator =
            std::ranges::min_element(
                available,
                [](
                    const auto* left,
                    const auto* right
                )
                -> auto {
                    return
                        left->registrationIndex
                        <
                        right->registrationIndex;
                }
            );


        auto* current =
            *iterator;


        available.erase(
            iterator
        );


        result.push_back(
            current
        );


        const auto outgoingIterator =
            outgoing.find(
                current->id
            );


        if (
            outgoingIterator ==
            outgoing.end()
        )
        {
            continue;
        }


        for (
            const auto dependent :
            outgoingIterator->second
        )
        {
            auto& count =
                indegree[dependent];


            --count;


            if (count == 0)
            {
                auto* system =
                    find(
                        dependent
                    );


                assert(
                    system != nullptr
                );


                if (system != nullptr)
                {
                    available.push_back(
                        system
                    );
                }
            }
        }
    }


    assert(
        std::ranges::count_if(
            phaseSystems,
            [](
                const auto* system
            )
            -> auto {
                return system != nullptr;
            }
        )
        ==
        phaseSystems.size()
    );


    const auto produced =
        std::ranges::count_if(
            result,
            [phase](
                const auto* system
            )
            -> auto {
                return system->phase == phase;
            }
        );


    assert(
        produced == phaseSystems.size() &&
        "Scheduler dependency cycle detected"
    );
}


auto Scheduler::find(
    SystemID id
) -> SystemEntry*
{
    const auto iterator =
        lookup_.find(
            id
        );


    if (iterator == lookup_.end())
    {
        return nullptr;
    }


    return iterator->second;
}


auto Scheduler::find(
    SystemID id
) const -> const SystemEntry*
{
    const auto iterator =
        lookup_.find(
            id
        );


    if (iterator == lookup_.end())
    {
        return nullptr;
    }


    return iterator->second;
}


}
