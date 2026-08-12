#include "ECS/Asset/AssetRegistry.hpp"
#include "ECS/Asset/AssetHandle.hpp"

#include <cstddef>


namespace ECS
{


auto AssetRegistry::acquireSlot()
    -> AssetIndex
{
    if (!freeSlots_.empty())
    {
        const auto index =
            freeSlots_.back();


        freeSlots_.pop_back();


        return index;
    }


    const auto index =
        static_cast<AssetIndex>(
            assets_.size()
        );


    assets_.emplace_back();


    return index;
}


auto AssetRegistry::size() const
    -> std::size_t
{
    std::size_t count = 0;


    for (const auto& entry : assets_)
    {
        if (entry.asset != nullptr)
        {
            ++count;
        }
    }


    return count;
}


}
