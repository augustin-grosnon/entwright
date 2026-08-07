#pragma once

#include "Core/Types.hpp"
#include "ECS/Component/Component.hpp"
#include "ECS/Component/ComponentStorage.hpp"
#include "ECS/Component/ComponentStorageBase.hpp"
#include "ECS/Core/EntitySignatures.hpp"
#include "ECS/Entity.hpp"
#include "ECS/QueryAccess.hpp"

#include <cassert>
#include <cstddef>
#include <memory>
#include <unordered_map>


namespace ECS
{


class ComponentManager
{
public:

    explicit ComponentManager(
        EntitySignatures& signatures
    );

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

        signatures_.add(
            entity,
            ComponentTraits<T>::id()
        );
    }


    template<Component T>
    void remove(
        Entity entity
    )
    {
        getStorage<T>()
            .remove(entity);

        signatures_.remove(
            entity,
            ComponentTraits<T>::id()
        );
    }


    template<Component T>
    auto has(
        Entity entity
    ) const -> bool
    {
        return getStorage<T>()
            .contains(entity);
    }


    template<Component T>
    auto get(
        Entity entity
    ) -> T&
    {
        return getStorage<T>()
            .get(entity);
    }


    template<Component T>
    auto get(
        Entity entity
    ) const -> const T&
    {
        return getStorage<T>()
            .get(entity);
    }


    void removeEntity(
        Entity entity
    );


    [[nodiscard]]
    auto getStorageBase(
        ComponentID id
    ) -> QueryAccess*;

    [[nodiscard]]
    auto getStorageBase(
        ComponentID id
    ) const -> const QueryAccess*;


    template<Component T>
    [[nodiscard]]
    auto getComponent(
        Entity entity
    ) -> T&
    {
        return getStorage<T>()
            .get(entity);
    }


    template<Component T>
    [[nodiscard]]
    auto storageSize() const -> std::size_t
    {
        return getStorage<T>()
            .size();
    }


private:

    template<Component T>
    auto getStorage() -> ComponentStorage<T>&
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
    auto getStorage() const -> const ComponentStorage<T>&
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


    struct StorageWrapperBase :
        ComponentStorageBase // * this is simply a rename, we might want to check if we want to keep it
    {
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


    EntitySignatures& signatures_;


    std::unordered_map<
        ComponentID,
        std::unique_ptr<StorageWrapperBase>
    > storages_;
};


}
