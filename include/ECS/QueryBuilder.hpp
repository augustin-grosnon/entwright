#pragma once

#include "ECS/QueryCache.hpp"
#include "ECS/Signature.hpp"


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
