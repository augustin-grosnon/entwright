#pragma once

#include "ECS/System/System.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>


namespace ECS
{


class Scheduler
{
private:

    using SystemID =
        std::type_index;


    struct SystemEntry;


public:

    class Registration
    {
    public:

        Registration(
            Scheduler& scheduler,
            SystemEntry& entry
        )
            :
            scheduler_(scheduler),
            entry_(entry)
        {
        }


        auto at(
            SystemPhase phase
        ) -> Registration&;


        template<System T>
        auto after() -> Registration&;


        template<System T>
        auto before() -> Registration&;


    private:

        Scheduler& scheduler_;

        SystemEntry& entry_;
    };


    Scheduler() = default;

    Scheduler(
        const Scheduler&
    ) = delete;

    Scheduler(
        Scheduler&&
    ) noexcept = default;

    auto operator=(
        const Scheduler&
    ) -> Scheduler& = delete;

    auto operator=(
        Scheduler&&
    ) noexcept -> Scheduler& = default;

    ~Scheduler() = default;


    template<System T>
    auto add()
        -> Registration;


    template<System T, typename... Arguments>
    auto add(
        Arguments&&... arguments
    )
        -> Registration;


    template<System T>
    auto pause()
        -> void;


    template<System T>
    auto resume()
        -> void;


    auto run(
        SystemContext& context,
        SystemPhase phase
    ) -> void;


    [[nodiscard]]
    auto size() const
        -> std::size_t;


private:

    struct SystemEntry
    {
        virtual ~SystemEntry() = default;


        virtual auto execute(
            SystemContext& context
        ) -> void = 0;


        SystemID id =
            SystemID(typeid(void));


        std::size_t registrationIndex = 0;


        SystemPhase phase =
            SystemPhase::Gameplay;


        bool enabled = true;


        std::vector<SystemID> dependencies;
    };


    template<typename T>
    struct TypedSystemEntry final :
        SystemEntry
    {
        template<typename... Arguments>
        explicit TypedSystemEntry(
            Arguments&&... arguments
        )
            :
            system_(
                std::forward<Arguments>(
                    arguments
                )...
            )
        {
        }


        auto execute(
            SystemContext& context
        ) -> void override
        {
            system_(context);
        }


        T system_;
    };


    template<System T>
    [[nodiscard]]
    auto find()
        -> SystemEntry*;


    template<System T>
    [[nodiscard]]
    auto find() const
        -> const SystemEntry*;


    [[nodiscard]]
    auto find(
        SystemID id
    ) -> SystemEntry*;


    [[nodiscard]]
    auto find(
        SystemID id
    ) const -> const SystemEntry*;


    auto markDirty()
        -> void;


    auto rebuildSchedule()
        -> void;


    auto buildPhaseSchedule(
        SystemPhase phase,
        std::vector<SystemEntry*>& result
    ) -> void;


    std::vector<
        std::unique_ptr<SystemEntry>
    > systems_;


    std::unordered_map<
        SystemID,
        SystemEntry*
    > lookup_;


    std::vector<SystemEntry*> executionOrder_;


    bool scheduleDirty_ = true;
};


inline auto Scheduler::Registration::at(
    SystemPhase phase
) -> Registration&
{
    entry_.phase = phase;

    scheduler_.markDirty();

    return *this;
}


template<System T>
auto Scheduler::Registration::after()
    -> Registration&
{
    const auto dependencyID =
        SystemID(typeid(T));


    auto* dependency =
        scheduler_.find(
            dependencyID
        );


    assert(
        dependency != nullptr &&
        "Scheduler dependency system is not registered"
    );


    if (dependency == nullptr)
    {
        return *this;
    }


    assert(
        dependency->phase == entry_.phase &&
        "Scheduler dependencies must use the same phase"
    );


    if (
        std::ranges::find(
            entry_.dependencies,
            dependencyID
        )
        ==
        entry_.dependencies.end()
    )
    {
        entry_.dependencies.push_back(
            dependencyID
        );
    }


    scheduler_.markDirty();

    return *this;
}


template<System T>
auto Scheduler::Registration::before()
    -> Registration&
{
    const auto dependencyID =
        SystemID(typeid(T));


    auto* dependency =
        scheduler_.find(
            dependencyID
        );


    assert(
        dependency != nullptr &&
        "Scheduler dependency system is not registered"
    );


    if (dependency == nullptr)
    {
        return *this;
    }


    assert(
        dependency->phase == entry_.phase &&
        "Scheduler dependencies must use the same phase"
    );


    if (
        std::ranges::find(
            dependency->dependencies,
            entry_.id
        )
        ==
        dependency->dependencies.end()
    )
    {
        dependency->dependencies.push_back(
            entry_.id
        );
    }


    scheduler_.markDirty();

    return *this;
}


template<System T>
auto Scheduler::add()
    -> Registration
{
    return add<T>(/* no arguments */);
}


template<System T, typename... Arguments>
auto Scheduler::add(
    Arguments&&... arguments
) -> Registration
{
    const auto id =
        SystemID(typeid(T));


    if (auto* existing = find<T>())
    {
        return Registration(
            *this,
            *existing
        );
    }


    auto system =
        std::make_unique<
            TypedSystemEntry<T>
        >(
            std::forward<Arguments>(
                arguments
            )...
        );


    auto* entry =
        system.get();


    entry->id =
        id;


    entry->registrationIndex =
        systems_.size();


    systems_.push_back(
        std::move(system)
    );


    lookup_.emplace(
        id,
        entry
    );


    markDirty();


    return Registration(
        *this,
        *entry
    );
}


template<System T>
auto Scheduler::pause()
    -> void
{
    if (auto* system = find<T>())
    {
        system->enabled = false;
    }
}


template<System T>
auto Scheduler::resume()
    -> void
{
    if (auto* system = find<T>())
    {
        system->enabled = true;
    }
}


template<System T>
auto Scheduler::find()
    -> SystemEntry*
{
    return find(
        SystemID(typeid(T))
    );
}


template<System T>
auto Scheduler::find() const
    -> const SystemEntry*
{
    return find(
        SystemID(typeid(T))
    );
}


}
