#include "ECS/Asset/AssetLoader.hpp"

#include <cstddef>

namespace ECS
{

auto AssetLoader::size() const -> std::size_t
{
    return loaders_.size();
}

} // namespace ECS
