#pragma once

#include "ECS/Core/EntitySignatures.hpp"
#include "ECS/Entity.hpp"
#include "ECS/EntityManager.hpp"
#include "ECS/Query/QueryBuilder.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Storage/StorageRegistry.hpp"

#include <utility>


namespace ECS
{


class World
{
public:

    World();


    [[nodiscard]]
    auto create()
        -> Entity;


    auto destroy(
        Entity entity
    ) -> void;


    template<typename T>
    auto add(
        Entity entity,
        T component
    ) -> void
    {
        storages_.add(
            entity,
            std::move(component)
        );
    }


    template<typename T>
    auto remove(
        Entity entity
    ) -> void
    {
        storages_.remove<T>(entity);
    }


    template<typename T>
    [[nodiscard]]
    auto has(
        Entity entity
    ) const -> bool
    {
        return storages_.has<T>(entity);
    }


    template<typename T>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> T&
    {
        return storages_.get<T>(entity);
    }


    template<typename... Components>
    [[nodiscard]]
    auto query()
        -> QueryBuilder<Components...>
    {
        return QueryBuilder<Components...>(
            *this,
            queries_,
            queryExecutor_
        );
    }


private:

    EntityManager entities_;

    EntitySignatures signatures_;

    StorageRegistry storages_;

    QueryCache queries_;

    QueryExecutor queryExecutor_;
};


}
