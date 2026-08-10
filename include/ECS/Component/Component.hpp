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
struct ComponentTraits // * this is probably a remnant of the old architecture that we might have to remove in a cleanup phase, currently replaced by the generic TypeID logic
{
    static auto id() -> ComponentID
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
