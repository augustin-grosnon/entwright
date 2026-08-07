#pragma once

#include "Core/Types.hpp"
#include "ECS/ComponentManager.hpp"
#include "ECS/Entity.hpp"
#include "ECS/EntitySignatures.hpp"
#include "ECS/QueryIterator.hpp"
#include "ECS/Signature.hpp"

#include <cstddef>


namespace ECS
{


template<typename... Components>
class Query
{
public:

    using Iterator =
        QueryIterator<Components...>;


    Query(
        ComponentManager& components,
        EntitySignatures& signatures,
        ComponentID iteratorComponent,
        ComponentMask required,
        ComponentMask excluded
    )
        :
        components_(components),
        signatures_(signatures),
        iteratorComponent_(iteratorComponent),
        required_(required),
        excluded_(excluded)
    {
    }


    [[nodiscard]]
    auto begin() -> Iterator
    {
        return Iterator(
            this,
            0
        );
    }


    [[nodiscard]]
    auto end() -> Iterator
    {
        return Iterator(
            this,
            size()
        );
    }


private:

    friend class QueryIterator<Components...>;


    [[nodiscard]]
    auto valid(
        Entity entity
    ) const -> bool
    {
        const auto& signature =
            signatures_.get(entity);


        return
            (signature & required_) == required_
            &&
            (signature & excluded_).none();
    }


    [[nodiscard]]
    auto size() const -> std::size_t;


    ComponentManager& components_;

    EntitySignatures& signatures_;

    ComponentID iteratorComponent_;

    ComponentMask required_;

    ComponentMask excluded_;
};


}
