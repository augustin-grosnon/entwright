#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Query/QueryContext.hpp"
#include "ECS/Query/QueryPlan.hpp"
#include "ECS/Storage/IStorage.hpp"


namespace ECS
{


auto QueryExecutor::execute(
    const QueryPlan& plan
) -> QueryContext
{
    const auto& definition =
        plan.definition();


    const IStorage* selected = nullptr;


    for (const auto& [type, storage] :
         storages_.storages())
    {
        if (!definition.required.test(type))
        {
            continue;
        }


        if (
            selected == nullptr
            ||
            storage->size()
            <
            selected->size()
        )
        {
            selected = storage.get();
        }
    }


    return QueryContext{
        .plan = &plan,
        .storage = selected
    };
}


}
