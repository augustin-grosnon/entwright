#pragma once

#include "ECS/Entity/EntitySignatures.hpp"
#include "ECS/Query/QueryContext.hpp"
#include "ECS/Query/QueryPlan.hpp"
#include "ECS/Storage/StorageRegistry.hpp"


namespace ECS
{


class QueryExecutor
{
public:

    QueryExecutor(
        StorageRegistry& storages,
        EntitySignatures& signatures
    )
        :
        storages_(storages),
        signatures_(signatures)
    {
    }


    [[nodiscard]]
    auto execute(
        const QueryPlan& plan
    ) -> QueryContext;


private:

    StorageRegistry& storages_;

    EntitySignatures& signatures_;
};


}
