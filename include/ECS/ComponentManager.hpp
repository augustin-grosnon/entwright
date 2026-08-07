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
        getStorage<T>()
            .add(
                entity,
                std::move(component)
            );
    }


    template<Component T>
    void remove(Entity entity)
    {
        getStorage<T>()
            .remove(entity);
    }


    template<Component T>
    bool has(Entity entity) const
    {
        return getStorage<T>()
            .contains(entity);
    }


    template<Component T>
    T& get(Entity entity)
    {
        return getStorage<T>()
            .get(entity);
    }


    template<Component T>
    const T& get(Entity entity) const
    {
        return getStorage<T>()
            .get(entity);
    }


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


            auto* pointer =
                storage.get();


            storages_.emplace(
                id,
                std::move(storage)
            );


            return pointer->storage;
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


    struct StorageBase
    {
        virtual ~StorageBase() = default;
    };


    template<Component T>
    struct StorageWrapper final :
        StorageBase
    {
        ComponentStorage<T> storage;
    };


    std::unordered_map<
        ComponentID,
        std::unique_ptr<StorageBase>
    > storages_;
};


}
