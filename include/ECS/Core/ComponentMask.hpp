#pragma once

#include "ECS/Core/TypeID.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>


namespace ECS
{


constexpr std::size_t MaxTypes = 256;


class ComponentMask // ? should we rename this file to `ComponentMask.hpp`?
{
public:

    constexpr auto set(
        TypeID id
    ) -> void
    {
        assert(
            id.value() < MaxTypes
        );


        const auto index =
            id.value();


        words_[index / 64]
            |= (1ULL << (index % 64));
    }


    constexpr auto reset(
        TypeID id
    ) -> void
    {
        assert(
            id.value() < MaxTypes
        );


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
        assert(
            id.value() < MaxTypes
        );


        const auto index =
            id.value();


        return (
            words_[index / 64]
            &
            (1ULL << (index % 64))
        ) != 0;
    }


    [[nodiscard]]
    constexpr auto contains(
        const ComponentMask& other
    ) const -> bool
    {
        for (std::size_t index = 0;
             index < words_.size();
             ++index)
        {
            if (
                (words_[index] & other.words_[index])
                != other.words_[index]
            )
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
        for (std::size_t index = 0;
             index < words_.size();
             ++index)
        {
            if (
                (words_[index] & other.words_[index])
                != 0
            )
            {
                return true;
            }
        }


        return false;
    }


    [[nodiscard]]
    constexpr auto operator==(
        const ComponentMask& other
    ) const -> bool
    {
        return words_ == other.words_;
    }


    [[nodiscard]]
    constexpr auto words() const
        -> const auto&
    {
        return words_;
    }


    [[nodiscard]]
    constexpr auto empty() const -> bool
    {
        return std::ranges::all_of(words_, [](std::uint64_t word) -> bool
            {
                return (word == 0);
            }
        );
    }


private:

    std::array<
        std::uint64_t,
        MaxTypes / 64
    > words_{};
};


}


namespace std
{


template<>
struct hash<ECS::ComponentMask>
{
    auto operator()(
        const ECS::ComponentMask& mask
    ) const noexcept
        -> std::size_t
    {
        std::size_t result = 0;


        for (const auto word : mask.words())
        {
            result ^= std::hash<std::uint64_t>{}(word)
                + 0x9e3779b9
                + (result << 6)
                + (result >> 2);
        }


        return result;
    }
};


}
