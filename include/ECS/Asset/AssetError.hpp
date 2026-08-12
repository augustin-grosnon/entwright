#pragma once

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
