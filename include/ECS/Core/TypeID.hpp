#ifndef ECS_CORE_TYPEID_HPP
#define ECS_CORE_TYPEID_HPP

#include <cstddef>
#include <cstdint>
#include <functional>

namespace ECS
{

using TypeIndex = std::uint32_t;

class TypeID
{
public:

    constexpr TypeID() = default;

    constexpr explicit TypeID(
        TypeIndex value
    )
        : value_(value)
    {
    }

    [[nodiscard]]
    constexpr auto value() const -> TypeIndex
    {
        return value_;
    }

    constexpr auto operator==(const TypeID&) const -> bool = default;

private:

    TypeIndex value_ = 0;
};

} // namespace ECS

template <> struct std::hash<ECS::TypeID>
{
    [[nodiscard]]
    auto operator()(
        ECS::TypeID id
    ) const noexcept -> std::size_t
    {
        return id.value();
    }
};

#endif // ECS_CORE_TYPEID_HPP
