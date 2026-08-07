#pragma once

#include "Core/Types.hpp"
#include "ECS/Entity.hpp"
#include "ECS/Signature.hpp"

#include <vector>


namespace ECS
{


class EntitySignatures
{
public:

    void addComponent(
        Entity entity,
        ComponentID component
    );


    void removeComponent(
        Entity entity,
        ComponentID component
    );


    [[nodiscard]]
    auto get(
        Entity entity
    ) const -> const ComponentMask&;


    void remove(
        Entity entity
    );


private:

    void ensureSize(
        Entity entity
    );


    std::vector<ComponentMask> signatures_;
};


}
