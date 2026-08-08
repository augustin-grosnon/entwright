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


    struct Dependency
    {
        SystemID from;

        SystemID to;
    };


public:

    class Registration
    {
    public:

        Registration(
            Scheduler& scheduler,
            SystemEntry& system
        )
            :
            scheduler_(scheduler),
            system_(system)
        {
        }


        template<System T>
        auto after()
            -> Registration&
        {
            scheduler_.addDependency(
                SystemID(typeid(T)),
                system_.id
            );


            return *this;
        }


        template<System T>
        auto before()
            -> Registration&
        {
            scheduler_.addDependency(
                system_.id,
                SystemID(typeid(T))
            );


            return *this;
        }


        auto at(
            SystemPhase phase
        ) -> Registration&;


    private:

        Scheduler& scheduler_;

        SystemEntry& system_;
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


    template<System T>
    auto add(
        T system
    ) -> Registration;


    template<System T>
    [[nodiscard]]
    auto get()
        -> T*;


    template<System T>
    [[nodiscard]]
    auto get() const
        -> const T*;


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


        virtual auto instance()
            -> void* = 0;


        [[nodiscard]]
        virtual auto instance() const
            -> const void* = 0;


        SystemID id =
            SystemID(typeid(void));


        std::size_t registrationIndex = 0;


        SystemPhase phase =
            SystemPhase::Gameplay;


        bool enabled = true;
    };


    template<System T>
    struct TypedSystemEntry final :
        SystemEntry
    {
        explicit TypedSystemEntry(
            T system
        )
            :
            system_(
                std::move(system)
            )
        {
        }


        auto execute(
            SystemContext& context
        ) -> void override
        {
            system_(context);
        }


        auto instance()
            -> void* override
        {
            return &system_;
        }


        [[nodiscard]]
        auto instance() const
            -> const void* override
        {
            return &system_;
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


    auto addDependency(
        SystemID from,
        SystemID to
    ) -> void;


    auto sortPhase(
        SystemPhase phase
    ) -> std::vector<SystemEntry*>;


    std::vector<
        std::unique_ptr<SystemEntry>
    > systems_;


    std::unordered_map<
        SystemID,
        SystemEntry*
    > lookup_;


    std::vector<Dependency> dependencies_;
};


template<System T>
auto Scheduler::add()
    -> Registration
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
            T{}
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


    return Registration(
        *this,
        *entry
    );
}


template<System T>
auto Scheduler::add(
    T system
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


    auto entry =
        std::make_unique<
            TypedSystemEntry<T>
        >(
            std::move(system)
        );


    auto* result =
        entry.get();


    result->id =
        id;


    result->registrationIndex =
        systems_.size();


    systems_.push_back(
        std::move(entry)
    );


    lookup_.emplace(
        id,
        result
    );


    return Registration(
        *this,
        *result
    );
}


template<System T>
auto Scheduler::get()
    -> T*
{
    auto* entry = find<T>();

    if (entry == nullptr)
    {
        return nullptr;
    }

    return static_cast<T*>(
        entry->instance()
    );
}


template<System T>
auto Scheduler::get() const
    -> const T*
{
    const auto* entry = find<T>();

    if (entry == nullptr)
    {
        return nullptr;
    }

    return static_cast<const T*>(
        entry->instance()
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
