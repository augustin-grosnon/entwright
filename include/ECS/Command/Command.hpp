#pragma once

#include "ECS/Component/Component.hpp"
#include "ECS/Entity/Entity.hpp"

#include <utility>


namespace ECS
{


class World;


class Command
{
public:

    virtual ~Command() = default;


    virtual auto execute(
        World& world
    ) -> void = 0;
};


template<Component Component>
class AddCommand final :
    public Command
{
public:

    AddCommand(
        Entity entity,
        Component component
    )
        :
        entity_(entity),
        component_(std::move(component))
    {
    }


    auto execute(
        World& world
    ) -> void override;


private:

    Entity entity_;

    Component component_;
};


template<Component Component>
class ReplaceCommand final :
    public Command
{
public:

    ReplaceCommand(
        Entity entity,
        Component component
    )
        :
        entity_(entity),
        component_(std::move(component))
    {
    }


    auto execute(
        World& world
    ) -> void override;


private:

    Entity entity_;

    Component component_;
};


template<Component Component>
class RemoveCommand final :
    public Command
{
public:

    explicit RemoveCommand(
        Entity entity
    )
        :
        entity_(entity)
    {
    }


    auto execute(
        World& world
    ) -> void override;


private:

    Entity entity_;
};


class DestroyCommand final :
    public Command
{
public:

    explicit DestroyCommand(
        Entity entity
    )
        :
        entity_(entity)
    {
    }


    auto execute(
        World& world
    ) -> void override;


private:

    Entity entity_;
};


}
