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

    class Registration
    {
    public:

        Registration(
            Scheduler& scheduler,
            SystemID id
        )
            :
            scheduler_(scheduler),
            id_(id)
        {
        }


        auto at(
            SystemPhase phase
        ) -> Registration&;


        template<System T>
        auto after()
            -> Registration&;


    private:

        Scheduler& scheduler_;

        SystemID id_;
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


    template<ConfiguredSystem T>
    auto add(
        typename T::Config config
    ) -> Registration;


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
        TypedSystemEntry() = default;


        explicit TypedSystemEntry(
            typename T::Config config
        )
            :
            system_(
                std::move(config)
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


    template<typename T>
    [[nodiscard]]
    auto find()
        -> SystemEntry*;


    template<typename T>
    [[nodiscard]]
    auto find() const
        -> const SystemEntry*;


    [[nodiscard]]
    auto find(
        SystemID id
    ) -> SystemEntry*;


    std::vector<
        std::unique_ptr<SystemEntry>
    > systems_;


    std::unordered_map<
        SystemID,
        SystemEntry*
    > lookup_;
};


template<System T>
auto Scheduler::add()
    -> Registration
{
    const auto id =
        SystemID(typeid(T));


    if (lookup_.contains(id))
    {
        return {
            *this,
            id
        };
    }


    auto system =
        std::make_unique<
            TypedSystemEntry<T>
        >();


    auto* entry =
        system.get();


    systems_.push_back(
        std::move(system)
    );


    lookup_.emplace(
        id,
        entry
    );


    return {
        *this,
        id
    };
}


template<ConfiguredSystem T>
auto Scheduler::add(
    typename T::Config config
) -> Registration
{
    const auto id =
        SystemID(typeid(T));


    if (lookup_.contains(id))
    {
        return {
            *this,
            id
        };
    }


    auto system =
        std::make_unique<
            TypedSystemEntry<T>
        >(
            std::move(config)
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


    return {
        *this,
        id
    };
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


template<System T>
auto Scheduler::Registration::after()
    -> Registration&
{
    auto* system =
        scheduler_.find(
            id_
        );


    if (system == nullptr)
    {
        return *this;
    }


    system->dependencies.push_back(
        SystemID(typeid(T))
    );


    return *this;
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
