#ifndef ECS_ASSET_IASSET_HPP
#define ECS_ASSET_IASSET_HPP

namespace ECS
{

class IAsset
{
public:

    IAsset() = default;

    IAsset(const IAsset&) = delete;

    IAsset(IAsset&&) = delete;

    auto operator=(const IAsset&) -> IAsset& = delete;

    auto operator=(IAsset&&) -> IAsset& = delete;

    virtual ~IAsset() = default;
};

} // namespace ECS

#endif // ECS_ASSET_IASSET_HPP
