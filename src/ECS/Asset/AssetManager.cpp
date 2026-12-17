#include "ECS/Asset/AssetManager.hpp"

#include <cstddef>

namespace ECS
{

auto AssetManager::size() const -> std::size_t
{
    return registry_.size();
}

} // namespace ECS
