#ifndef ECS_STORAGE_ISTORAGE_HPP
#define ECS_STORAGE_ISTORAGE_HPP

#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"

#include <cstddef>
#include <vector>

namespace ECS
{

class IStorage
{
public:

    IStorage() = default;

    IStorage(const IStorage&) = delete;

    IStorage(IStorage&&) = delete;

    auto operator=(const IStorage&) -> IStorage& = delete;

    auto operator=(IStorage&&) -> IStorage& = delete;

    virtual ~IStorage() = default;

    [[nodiscard]]
    virtual auto type() const // * only here for testing purpose, might remove it later if unused
        -> TypeID = 0;

    virtual auto remove(Entity entity) -> void = 0;

    [[nodiscard]]
    virtual auto contains(Entity entity) const -> bool = 0;

    [[nodiscard]]
    virtual auto getRaw(Entity entity) -> void* = 0;

    [[nodiscard]]
    virtual auto getRaw(Entity entity) const -> const void* = 0;

    [[nodiscard]]
    virtual auto entities() const -> const std::vector<Entity>& = 0;

    [[nodiscard]]
    virtual auto size() const -> std::size_t = 0;
};

} // namespace ECS

#endif // ECS_STORAGE_ISTORAGE_HPP
