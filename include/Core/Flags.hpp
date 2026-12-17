#ifndef CORE_FLAGS_HPP
#define CORE_FLAGS_HPP

#include <type_traits>

namespace ECS
{

template <typename Enum>
    requires std::is_enum_v<Enum>
class Flags
{
public:

    using Underlying = std::underlying_type_t<Enum>;

    constexpr Flags() = default;

    constexpr explicit Flags(
        Enum value
    )
        : value_(static_cast<Underlying>(value))
    {
    }

    constexpr bool contains(
        Enum value
    ) const
    {
        return (value_ & static_cast<Underlying>(value)) != 0;
    }

    constexpr void add(
        Enum value
    )
    {
        value_ |= static_cast<Underlying>(value);
    }

    constexpr void remove(
        Enum value
    )
    {
        value_ &= ~static_cast<Underlying>(value);
    }

    constexpr Underlying value() const
    {
        return value_;
    }

private:

    Underlying value_ = 0;
};

} // namespace ECS

#endif // CORE_FLAGS_HPP
