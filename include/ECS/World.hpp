#pragma once

#include "ECS/Command/CommandBuffer.hpp"
#include "ECS/Command/CommandContext.hpp"
#include "ECS/Core/Signature.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntityManager.hpp"
#include "ECS/Entity/EntitySignatures.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryBuilder.hpp"
#include "ECS/Query/QueryCache.hpp"
#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Storage/StorageRegistry.hpp"

#include <utility>


namespace ECS
{


class World final :
    public QueryAccess,
    public CommandContext
{
public:

    World();


    [[nodiscard]]
    auto create()
        -> Entity;


    auto destroy(
        Entity entity
    ) -> void override;


    template<typename Component>
    auto add(
        Entity entity,
        Component component
    ) -> void
    {
        storages_.add(
            entity,
            std::move(component)
        );
    }


    auto addRaw(
        Entity entity,
        TypeID type,
        void* component
    ) -> void override;


    template<typename Component>
    auto remove(
        Entity entity
    ) -> void
    {
        storages_.remove<Component>(entity);
    }


    auto remove(
        Entity entity,
        TypeID type
    ) -> void override;


    template<typename Component>
    [[nodiscard]]
    auto has(
        Entity entity
    ) const -> bool
    {
        return storages_.has<Component>(entity);
    }


    template<typename Component>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> Component&
    {
        return storages_.get<Component>(entity);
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


    [[nodiscard]]
    auto signature(
        Entity entity
    ) const -> const ComponentMask& override;



    auto getComponent(
        Entity entity,
        TypeID type
    ) -> void* override;


    [[nodiscard]]
    auto commands()
        -> CommandBuffer&;


    auto commit()
        -> void;


private:

    EntityManager entities_;

    EntitySignatures signatures_;

    StorageRegistry storages_;

    QueryCache queries_;

    QueryExecutor queryExecutor_;

    CommandBuffer commands_;
};


}
