#include "ECS/Query/QueryExecutor.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Query/QueryContext.hpp"
#include "ECS/Query/QueryPlan.hpp"
#include "ECS/Storage/IStorage.hpp"
#include <cassert>


namespace ECS
{


auto QueryExecutor::execute(
    const QueryPlan& plan
) -> QueryContext
{
    const auto& definition =
        plan.definition();


    assert(
        !definition.required.empty()
        &&
        "Query requires at least one component"
    );


    const IStorage* selected = nullptr;

    TypeID selectedType{};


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

            selectedType = type;
        }
    }


    return QueryContext{
        .plan = &plan,
        .storage = selected
    };
}


}
