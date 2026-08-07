#pragma once

#include "ECS/Core/Signature.hpp"
#include "ECS/QueryCache.hpp"


namespace ECS
{


class QueryBuilder
{
public:

    explicit QueryBuilder(
        ComponentMask required
    );


    template<typename T>
    auto exclude() -> QueryBuilder&;


    [[nodiscard]]
    auto build() const -> QueryKey;


private:

    ComponentMask required_;

    ComponentMask excluded_;
};


}
