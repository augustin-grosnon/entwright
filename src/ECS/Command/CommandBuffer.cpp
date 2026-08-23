#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/World/World.hpp"
#include <cstddef>


namespace ECS
{


auto CommandBuffer::execute(
    World& world
) -> void
{
    const auto count =
        commands_.size();


    for (std::size_t index = 0; index < count; ++index)
    {
        commands_[index]->execute(
            world
        );
    }


    commands_.erase(
        commands_.begin(),
        commands_.begin() +
            static_cast<std::ptrdiff_t>(count)
    );
}


auto CommandBuffer::clear() -> void
{
    commands_.clear();
}


[[nodiscard]]
auto CommandBuffer::empty() const -> bool
{
    return commands_.empty();
}


[[nodiscard]]
auto CommandBuffer::size() const -> std::size_t
{
    return commands_.size();
}


}
