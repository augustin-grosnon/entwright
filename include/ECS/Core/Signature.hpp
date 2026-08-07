#pragma once

#include "ECS/Core/TypeID.hpp"

#include <array>
#include <cstddef>
#include <cstdint>


namespace ECS
{


constexpr std::size_t MaxTypes = 256;


class ComponentMask
{
public:

    constexpr auto set(
        TypeID id
    ) -> void
    {
        const auto index =
            id.value();


        words_[index / 64]
            |= (1ULL << (index % 64));
    }


    constexpr auto reset(
        TypeID id
    ) -> void
    {
        const auto index =
            id.value();


        words_[index / 64]
            &=
            ~(1ULL << (index % 64));
    }


    [[nodiscard]]
    constexpr auto test(
        TypeID id
    ) const -> bool
    {
        const auto index =
            id.value();


        return (words_[index / 64]
            &
            (1ULL << (index % 64))) != 0u;
    }


    [[nodiscard]]
    constexpr auto contains(
        const ComponentMask& other
    ) const -> bool
    {
        for (std::size_t i = 0;
             i < words_.size();
             ++i)
        {
            if ((words_[i] & other.words_[i])
                != other.words_[i])
            {
                return false;
            }
        }


        return true;
    }


    [[nodiscard]]
    constexpr auto intersects(
        const ComponentMask& other
    ) const -> bool
    {
        for (std::size_t i = 0;
             i < words_.size();
             ++i)
        {
            if ((words_[i] & other.words_[i]) != 0)
            {
                return true;
            }
        }


        return false;
    }


private:

    std::array<
        std::uint64_t,
        MaxTypes / 64
    > words_{};
};


}
