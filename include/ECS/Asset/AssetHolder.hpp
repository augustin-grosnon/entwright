#ifndef ECS_ASSET_ASSETHOLDER_HPP
#define ECS_ASSET_ASSETHOLDER_HPP

#include "ECS/Asset/IAsset.hpp"

#include <utility>

namespace ECS
{

template <typename T> class AssetHolder final : public IAsset
{
public:

    template <typename... Args>
    explicit AssetHolder(
        Args&&... args
    )
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-array-to-pointer-decay)
        : asset_(std::forward<Args>(args)...)
    {
    }

    [[nodiscard]]
    auto get() -> T&
    {
        return asset_;
    }

    [[nodiscard]]
    auto get() const -> const T&
    {
        return asset_;
    }

private:

    T asset_;
};

} // namespace ECS

#endif // ECS_ASSET_ASSETHOLDER_HPP
