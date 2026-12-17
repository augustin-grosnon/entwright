#include "ECS/Resource/ResourceRegistry.hpp"

#include <cstddef>

namespace ECS
{

auto ResourceRegistry::size() const -> std::size_t
{
    return resources_.size();
}

} // namespace ECS
