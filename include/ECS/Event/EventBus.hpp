#pragma once

#include "ECS/Event/Event.hpp"

#include <cstddef>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>


namespace ECS
{


class EventBus
{
public:

    EventBus() = default;

    EventBus(
        const EventBus&
    ) = delete;

    EventBus(
        EventBus&&
    ) noexcept = default;

    auto operator=(
        const EventBus&
    ) -> EventBus& = delete;

    auto operator=(
        EventBus&&
    ) noexcept -> EventBus& = default;

    ~EventBus() = default;


    template<Event T>
    auto emit(
        T event
    ) -> void
    {
        auto& storage =
            getOrCreate<T>();


        storage.events.push_back(
            std::move(event)
        );
    }


    template<Event T>
    [[nodiscard]]
    auto read()
        -> const std::vector<T>&
    {
        return getOrCreate<T>().events;
    }


    template<Event T>
    [[nodiscard]]
    auto read() const
        -> const std::vector<T>&
    {
        const auto iterator =
            events_.find(
                EventID(typeid(T))
            );


        if (iterator == events_.end())
        {
            static const std::vector<T> empty;

            return empty;
        }


        const auto* storage =
            static_cast<
                const TypedEventStorage<T>*
            >(
                iterator->second.get()
            );


        return storage->events;
    }


    template<Event T>
    [[nodiscard]]
    auto empty() const -> bool
    {
        return read<T>().empty();
    }


    template<Event T>
    [[nodiscard]]
    auto size() const -> std::size_t
    {
        return read<T>().size();
    }


    auto clear() -> void;


    [[nodiscard]]
    auto empty() const -> bool;


    [[nodiscard]]
    auto size() const -> std::size_t;


private:

    using EventID =
        std::type_index;


    struct EventStorage
    {
        virtual ~EventStorage() = default;


        virtual auto clear() -> void = 0;


        [[nodiscard]]
        virtual auto size() const
            -> std::size_t = 0;
    };


    template<Event T>
    struct TypedEventStorage final :
        EventStorage
    {
        std::vector<T> events;


        auto clear() -> void override
        {
            events.clear();
        }


        [[nodiscard]]
        auto size() const -> std::size_t override
        {
            return events.size();
        }
    };


    template<Event T>
    [[nodiscard]]
    auto getOrCreate()
        -> TypedEventStorage<T>&
    {
        const auto id =
            EventID(typeid(T));


        const auto iterator =
            events_.find(id);


        if (iterator != events_.end())
        {
            return *static_cast<
                TypedEventStorage<T>*
            >(
                iterator->second.get()
            );
        }


        auto storage =
            std::make_unique<
                TypedEventStorage<T>
            >();


        auto* result =
            storage.get();


        events_.emplace(
            id,
            std::move(storage)
        );


        return *result;
    }


    std::unordered_map<
        EventID,
        std::unique_ptr<EventStorage>
    > events_;
};


}
