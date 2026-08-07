#pragma once

#include "ECS/Component.hpp"
#include "ECS/ComponentStorage.hpp"

#include <memory>
#include <unordered_map>


namespace ECS
{


class ComponentManager
{
public:

    template<Component T>
    void add(
        Entity entity,
        T component
    )
    {
        auto& storage =
            getStorage<T>();


        storage.add(
            entity,
            std::move(component)
        );
    }


    template<Component T>
    void remove(
        Entity entity
    )
    {
        getStorage<T>()
            .remove(entity);
    }


    template<Component T>
    bool has(
        Entity entity
    ) const
    {
        return getStorage<T>()
            .contains(entity);
    }


    template<Component T>
    T& get(
        Entity entity
    )
    {
        return getStorage<T>()
            .get(entity);
    }


    template<Component T>
    const T& get(
        Entity entity
    ) const
    {
        return getStorage<T>()
            .get(entity);
    }


    void removeEntity(
        Entity entity
    );


private:

    template<Component T>
    ComponentStorage<T>& getStorage()
    {
        const auto id =
            ComponentTraits<T>::id();


        auto iterator =
            storages_.find(id);


        if (iterator == storages_.end())
        {
            auto storage =
                std::make_unique<
                    StorageWrapper<T>
                >();


            auto* result =
                storage.get();


            storages_.emplace(
                id,
                std::move(storage)
            );


            return result->storage;
        }


        return static_cast<
            StorageWrapper<T>&
        >(
            *iterator->second
        ).storage;
    }


    template<Component T>
    const ComponentStorage<T>& getStorage() const
    {
        const auto id =
            ComponentTraits<T>::id();


        auto iterator =
            storages_.find(id);


        assert(
            iterator != storages_.end()
        );


        return static_cast<
            const StorageWrapper<T>&
        >(
            *iterator->second
        ).storage;
    }


    struct StorageWrapperBase
    {
        virtual ~StorageWrapperBase() = default;

        virtual void remove(
            Entity entity
        ) = 0;
    };


    template<Component T>
    struct StorageWrapper final :
        StorageWrapperBase
    {
        ComponentStorage<T> storage;


        void remove(
            Entity entity
        ) override
        {
            storage.remove(entity);
        }
    };


    std::unordered_map<
        ComponentID,
        std::unique_ptr<StorageWrapperBase>
    > storages_;
};


}
