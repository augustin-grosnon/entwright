#ifndef ECS_RESOURCE_IRESOURCE_HPP
#define ECS_RESOURCE_IRESOURCE_HPP

#include "ECS/Core/TypeID.hpp"

namespace ECS
{

class IResource
{
public:

    IResource() = default;

    IResource(const IResource&) = delete;

    IResource(IResource&&) = delete;

    auto operator=(const IResource&) -> IResource& = delete;

    auto operator=(IResource&&) -> IResource& = delete;

    virtual ~IResource() = default;

    [[nodiscard]]
    virtual auto type() const -> TypeID = 0;
};

} // namespace ECS

#endif // ECS_RESOURCE_IRESOURCE_HPP
