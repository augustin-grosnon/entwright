#include "ECS/Event/EventBus.hpp"

#include <cstddef>

namespace ECS
{

auto EventBus::clear() -> void
{
    for (auto& [type, storage] : events_)
    {
        static_cast<void>(type);

        storage->clear();
    }
}

auto EventBus::empty() const -> bool
{
    return size() == 0;
}

auto EventBus::size() const -> std::size_t
{
    std::size_t count = 0;

    for (const auto& [type, storage] : events_)
    {
        static_cast<void>(type);

        count += storage->size();
    }

    return count;
}

} // namespace ECS
