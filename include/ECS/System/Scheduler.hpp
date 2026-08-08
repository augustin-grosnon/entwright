#pragma once

#include "ECS/System/System.hpp"
#include "ECS/System/SystemContext.hpp"
#include "ECS/System/SystemPhase.hpp"

#include <cstddef>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>


namespace ECS
{


class Scheduler
{
private:

    struct SystemEntry;


    using SystemID =
        std::type_index;


public:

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
    auto add(
        SystemPhase phase
    ) -> Scheduler&;


    template<System T>
    auto pause() -> void;


    template<System T>
    auto resume() -> void;


    auto run(
        SystemContext& context,
        SystemPhase phase
    ) -> void;


    [[nodiscard]]
    auto size() const -> std::size_t;


private:

    struct SystemEntry
    {
        virtual ~SystemEntry() = default;


        virtual auto execute(
            SystemContext& context
        ) -> void = 0;


        SystemPhase phase =
            SystemPhase::Gameplay;


        bool enabled = true;


        std::vector<SystemID> dependencies;
    };


    template<typename T>
    struct TypedSystemEntry final :
        SystemEntry
    {
        explicit TypedSystemEntry(
            SystemPhase systemPhase
        )
        {
            this->phase = systemPhase;
        }


        auto execute(
            SystemContext& context
        ) -> void override
        {
            system_(context);
        }


        T system_;
    };


    template<typename T>
    [[nodiscard]]
    auto find()
        -> SystemEntry*;


    template<typename T>
    [[nodiscard]]
    auto find() const
        -> const SystemEntry*;


    std::vector<
        std::unique_ptr<SystemEntry>
    > systems_;


    std::unordered_map<
        SystemID,
        SystemEntry*
    > lookup_;
};


template<System T>
auto Scheduler::add(
    SystemPhase phase
) -> Scheduler&
{
    const auto id =
        SystemID(typeid(T));


    if (lookup_.contains(id))
    {
        return *this;
    }


    auto system =
        std::make_unique<
            TypedSystemEntry<T>
        >(
            phase
        );


    auto* entry =
        system.get();


    systems_.push_back(
        std::move(system)
    );


    lookup_.emplace(
        id,
        entry
    );


    return *this;
}


template<System T>
auto Scheduler::pause() -> void
{
    if (auto* system = find<T>())
    {
        system->enabled = false;
    }
}


template<System T>
auto Scheduler::resume() -> void
{
    if (auto* system = find<T>())
    {
        system->enabled = true;
    }
}


template<typename T>
auto Scheduler::find()
    -> SystemEntry*
{
    const auto iterator =
        lookup_.find(
            SystemID(typeid(T))
        );


    if (iterator == lookup_.end())
    {
        return nullptr;
    }


    return iterator->second;
}


template<typename T>
auto Scheduler::find() const
    -> const SystemEntry*
{
    const auto iterator =
        lookup_.find(
            SystemID(typeid(T))
        );


    if (iterator == lookup_.end())
    {
        return nullptr;
    }


    return iterator->second;
}


}
