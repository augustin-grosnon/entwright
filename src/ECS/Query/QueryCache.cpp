    #include "ECS/Query/QueryCache.hpp"
    #include "ECS/Query/QueryDefinition.hpp"
    #include "ECS/Query/QueryPlan.hpp"
    #include <memory>
    #include <utility>


    namespace ECS
    {


    auto QueryCache::get(
        QueryDefinition definition
    ) -> QueryPlan&
    {
        const auto iterator =
            cache_.find(definition);


        if (iterator != cache_.end())
        {
            return *iterator->second;
        }


        auto plan =
            std::make_unique<QueryPlan>(
                definition
            );


        auto* result =
            plan.get();


        cache_.emplace(
            definition,
            std::move(plan)
        );


        return *result;
    }


    }
