#ifndef ECS_ASSET_ASSETERROR_HPP
#define ECS_ASSET_ASSETERROR_HPP

#include <cstdint>

namespace ECS
{

enum class AssetError : std::uint8_t
{
    FileNotFound,

    FileReadFailed,

    UnsupportedFormat,

    InvalidData,

    LoaderNotRegistered
};

}

#endif // ECS_ASSET_ASSETERROR_HPP
