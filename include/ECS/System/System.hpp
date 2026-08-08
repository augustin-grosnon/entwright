#pragma once

#include "ECS/System/SystemContext.hpp"


namespace ECS
{


template<typename T>
concept System =
requires(
    T system,
    SystemContext& context
)
{
    system(context);
};


}
