#pragma once

#include "ECS/Core/Types.hpp"

#include <atomic>
#include <typeinfo>


namespace ECS
{

class ComponentRegistry
{
public:

    static auto nextID() -> ComponentID
    {
        return nextID_.fetch_add(1);
    }


private:

    inline static std::atomic<ComponentID> nextID_ = 1;
};


template<typename T>
struct ComponentTraits
{
    static ComponentID id()
    {
        static const ComponentID value =
            ComponentRegistry::nextID();

        return value;
    }


    static auto name() -> const char*
    {
        return typeid(T).name();
    }
};


template<typename T>
concept Component =
requires
{
    ComponentTraits<T>::id();
    ComponentTraits<T>::name();
};

}
