#pragma once

#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeInfo.hpp"

#include <atomic>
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
        return TypeID{
            nextID_.fetch_add(1)
        };
    }


    inline static std::atomic<TypeIndex> nextID_ = 1; // * atomic for future multithreading purpose, but could be removed for now
};


}
