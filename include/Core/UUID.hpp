#pragma once

#include <array>
#include <compare>
#include <cstdint>
#include <string>


namespace ECS
{

class UUID
{
public:

    UUID();


    explicit UUID(
        std::array<std::uint8_t, 16> bytes
    );


    static auto random() -> UUID;


    [[nodiscard]]
    auto toString() const -> std::string;


    auto operator<=>(const UUID&) const -> std::strong_ordering = default;


private:

    std::array<std::uint8_t, 16> bytes_;
};


}
