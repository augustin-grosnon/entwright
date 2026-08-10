#pragma once

#include "ECS/Core/TypeID.hpp"


namespace ECS
{


class IResource
{
public:

    virtual ~IResource() = default;


    [[nodiscard]]
    virtual auto type() const
        -> TypeID = 0;
};


}
