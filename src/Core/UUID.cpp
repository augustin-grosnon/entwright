#include "Core/UUID.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <ios>
#include <random>
#include <sstream>
#include <string>


namespace ECS
{


UUID::UUID()
    :
    bytes_{}
{
}


UUID::UUID(
    std::array<std::uint8_t, 16> bytes
)
    :
    bytes_(bytes)
{
}


auto UUID::random() -> UUID
{
    std::random_device device;

    std::array<std::uint8_t, 16> bytes{};

    for (auto& byte : bytes)
    {
        byte =
            static_cast<std::uint8_t>(
                device()
            );
    }

    return UUID(bytes);
}


auto UUID::toString() const -> std::string
{
    std::stringstream stream;

    for (std::size_t i = 0; i < bytes_.size(); ++i)
    {
        if (i == 4 || i == 6 || i == 8 || i == 10)
        {
            stream << '-';
        }

        stream
            << std::hex
            << std::setw(2)
            << std::setfill('0')
            << static_cast<int>(bytes_[i]);
    }

    return stream.str();
}


}
