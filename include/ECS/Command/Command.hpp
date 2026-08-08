#pragma once

#include "ECS/Command/CommandContext.hpp"

#include <functional>
#include <utility>


namespace ECS
{


class Command
{
public:

    explicit Command(
        std::function<void(CommandContext&)> function
    )
        :
        function_(std::move(function))
    {
    }


    auto execute(
        CommandContext& context
    ) -> void
    {
        function_(context);
    }


private:

    std::function<void(CommandContext&)> function_;
};


}
