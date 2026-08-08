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


namespace
{


[[nodiscard]]
auto phaseIndex(
    SystemPhase phase
) -> int
{
    return static_cast<int>(
        phase
    );
}


}


auto Scheduler::Registration::at(
    SystemPhase phase
) -> Registration&
{
    system_.phase =
        phase;


    return *this;
}


auto Scheduler::run(
    SystemContext& context,
    SystemPhase phase
) -> void
{
    context.setPhase(
        phase
    );


    const auto systems =
        sortPhase(
            phase
        );


    for (auto* system : systems)
    {
        if (!system->enabled)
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


auto Scheduler::addDependency(
    SystemID from,
    SystemID to
) -> void
{
    if (from == to)
    {
        assert(
            false
            &&
            "Scheduler system cannot depend on itself"
        );


        return;
    }


    const auto duplicate =
        std::ranges::find_if(
            dependencies_,
            [from, to](
                const auto& dependency
            )
            -> auto {
                return
                    dependency.from == from
                    &&
                    dependency.to == to;
            }
        );


    if (
        duplicate != dependencies_.end()
    )
    {
        return;
    }


    dependencies_.push_back(
        Dependency{
            .from = from,
            .to = to
        }
    );
}


auto Scheduler::sortPhase(
    SystemPhase phase
) -> std::vector<SystemEntry*>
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
        return {};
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


    for (const auto& dependency :
         dependencies_)
    {
        auto* from =
            find(
                dependency.from
            );


        auto* to =
            find(
                dependency.to
            );


        assert(
            from != nullptr
            &&
            "Scheduler dependency source is not registered"
        );


        assert(
            to != nullptr
            &&
            "Scheduler dependency target is not registered"
        );


        if (
            from == nullptr
            ||
            to == nullptr
        )
        {
            continue;
        }


        if (
            phaseIndex(from->phase)
            >
            phaseIndex(to->phase)
        )
        {
            assert(
                false
                &&
                "Scheduler dependency violates phase ordering"
            );


            continue;
        }


        if (
            from->phase != phase
            ||
            to->phase != phase
        )
        {
            continue;
        }


        ++indegree[
            to->id
        ];


        outgoing[
            from->id
        ].push_back(
            to->id
        );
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


    std::vector<SystemEntry*> result;

    result.reserve(
        phaseSystems.size()
    );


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
                indegree[
                    dependent
                ];


            --count;


            if (count == 0)
            {
                auto* system =
                    find(
                        dependent
                    );


                assert(
                    system != nullptr
                    &&
                    "Scheduler dependency system disappeared"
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
        result.size() == phaseSystems.size()
        &&
        "Scheduler dependency cycle detected"
    );


    return result;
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
) const
    -> const SystemEntry*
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
