#pragma once

#include "ECS/Signature.hpp"

#include <cstddef>
#include <unordered_map>


namespace ECS
{


struct QueryKey
{
    ComponentMask required;

    ComponentMask excluded;


    auto operator==(const QueryKey&) const -> bool = default;
};


struct QueryKeyHash
{
    auto operator()(const QueryKey& key) const -> std::size_t;
};


class QueryCache
{
public:

    [[nodiscard]]
    auto contains(
        const QueryKey& key
    ) const -> bool;


    void insert(
        QueryKey key
    );


private:

    std::unordered_map<
        QueryKey,
        bool,
        QueryKeyHash
    > cache_;
};


}
