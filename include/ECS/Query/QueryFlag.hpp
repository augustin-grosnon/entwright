#ifndef ECS_QUERY_QUERYFLAG_HPP
#define ECS_QUERY_QUERYFLAG_HPP

#include <cstdint>
#include <utility>

namespace ECS
{

enum class QueryFlag : std::uint8_t
{
    None = 0,
    IncludeEntity = 1U << 0U
};

[[nodiscard]]
constexpr auto operator|(
    QueryFlag left, QueryFlag right
) -> QueryFlag
{
    return static_cast<QueryFlag>(std::to_underlying(left) | std::to_underlying(right));
}

[[nodiscard]]
constexpr auto hasFlag(
    QueryFlag flags, QueryFlag flag
) -> bool
{
    return (std::to_underlying(flags) & std::to_underlying(flag)) != 0;
}

} // namespace ECS

#endif // ECS_QUERY_QUERYFLAG_HPP
