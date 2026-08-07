#include "ECS/QueryCache.hpp"

#include <cstddef>


namespace ECS
{


auto QueryKeyHash::operator()(
    const QueryKey& key
) const -> std::size_t
{
    return
        key.required.to_ullong()
        ^
        (key.excluded.to_ullong() << 1);
}


auto QueryCache::contains(
    const QueryKey& key
) const -> bool
{
    return cache_.contains(key);
}


void QueryCache::insert(
    QueryKey key
)
{
    cache_.emplace(
        key, // * we are not using std::move here because QueryKey is trivially copyable, but we might need to update that if QueryKey changes
        true
    );
}


}
