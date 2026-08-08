#pragma once

#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Query/QueryBuilder.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/System/SystemPhase.hpp"
#include "ECS/World.hpp"


namespace ECS
{


class QueryAccess;


class SystemContext
{
public:

    SystemContext(
        QueryAccess& access,
        QueryCache& queries,
        QueryExecutor& executor,
        CommandBuffer& commands,
        float deltaTime
    )
        :
        access_(access),
        queries_(queries),
        executor_(executor),
        commands_(commands),
        deltaTime_(deltaTime)
    {
    }


    template<typename... Components>
    [[nodiscard]]
    auto query()
        -> QueryBuilder<Components...>
    {
        return QueryBuilder<Components...>(
            access_,
            queries_,
            executor_
        );
    }


    [[nodiscard]]
    auto commands()
        -> CommandBuffer&
    {
        return commands_;
    }


    [[nodiscard]]
    auto phase() const
        -> SystemPhase
    {
        return phase_;
    }


    [[nodiscard]]
    auto deltaTime() const
        -> float
    {
        return deltaTime_;
    }


private:

    friend class Scheduler;


    auto setPhase(
        SystemPhase phase
    ) -> void
    {
        phase_ = phase;
    }


    QueryAccess& access_;

    QueryCache& queries_;

    QueryExecutor& executor_;

    CommandBuffer& commands_;

    SystemPhase phase_{SystemPhase::Input};

    float deltaTime_;
};


}
