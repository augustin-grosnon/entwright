#ifndef ECS_RESOURCE_RESOURCEHOLDER_HPP
#define ECS_RESOURCE_RESOURCEHOLDER_HPP

#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Resource/IResource.hpp"
#include "ECS/Resource/Resource.hpp"

#include <utility>

namespace ECS
{

template <Resource T> class ResourceHolder final : public IResource
{
public:

    template <typename... Args>
    explicit ResourceHolder(
        Args&&... args
    )
        : value_(
              std::forward<Args>(
                  args
              )... // TODO: allow this at other places (including at least components and systems)
          )
    {
    }

    explicit ResourceHolder(
        T value
    )
        : value_(std::move(value))
    {
    }

    [[nodiscard]]
    auto type() const -> TypeID override
    {
        return TypeRegistry::id<T>();
    }

    [[nodiscard]]
    auto get() -> T&
    {
        return value_;
    }

    [[nodiscard]]
    auto get() const -> const T&
    {
        return value_;
    }

private:

    T value_;
};

} // namespace ECS

#endif // ECS_RESOURCE_RESOURCEHOLDER_HPP
