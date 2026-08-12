#pragma once

#include "ECS/Asset/IAsset.hpp"

#include <utility>


namespace ECS
{


template<typename T>
class AssetHolder final :
    public IAsset
{
public:

    template<typename... Args>
    explicit AssetHolder(
        Args&&... args
    )
        :
        asset_(
            std::forward<Args>(args)...
        )
    {
    }


    [[nodiscard]]
    auto get()
        -> T&
    {
        return asset_;
    }


    [[nodiscard]]
    auto get() const
        -> const T&
    {
        return asset_;
    }


private:

    T asset_;
};


}
