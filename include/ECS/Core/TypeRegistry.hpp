#pragma once

#include "ECS/Core/ComponentLimits.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeInfo.hpp"

#include <stdexcept>
#include <typeinfo>


namespace ECS
{


class TypeRegistry
{
public:

    template<typename T>
    [[nodiscard]]
    static auto id()
        -> TypeID
    {
        static const TypeID value =
            create();


        return value;
    }


    template<typename T>
    [[nodiscard]]
    static auto info()
        -> const TypeInfo&
    {
        static const TypeInfo value
        {
            .id = id<T>(),

            .name = typeid(T).name(),

            .size = sizeof(T),

            .alignment = alignof(T)
        };


        return value;
    }


private:

    [[nodiscard]]
    static auto create()
        -> TypeID
    {
        if (nextID_ >= MaxTypes)
        {
            throw std::runtime_error(
                "ECS component type limit exceeded"
            );
        }


        return TypeID{
            nextID_++
        };
    }


    inline static TypeIndex nextID_ = 1;
};


}
