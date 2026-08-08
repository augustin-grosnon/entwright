#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Command/CommandContext.hpp"
#include "ECS/Entity/Entity.hpp"


namespace ECS
{


auto CommandBuffer::clear()
    -> void
{
    commands_.clear();
}


auto CommandBuffer::execute(
    CommandContext& context
) -> void
{
    for (auto& command : commands_)
    {
        command.execute(context);
    }


    clear();
}


auto CommandBuffer::destroy(
    Entity entity
) -> void
{
    commands_.emplace_back(
        [
            entity
        ](CommandContext& context)
        {
            context.destroy(entity);
        }
    );
}


}
