#pragma once

#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntitySignatures.hpp"
#include "ECS/Storage/IStorage.hpp"
#include "ECS/Storage/Storage.hpp"

#include <cassert>
#include <memory>
#include <unordered_map>
#include <utility>


namespace ECS
{


class StorageRegistry
{
private:

    using StorageMap =
        std::unordered_map<
            TypeID,
            std::unique_ptr<IStorage>
        >;


public:

    explicit StorageRegistry(
        EntitySignatures& signatures
    )
        :
        signatures_(signatures)
    {
    }


    template<typename T>
    auto add(
        Entity entity,
        T component
    ) -> void
    {
        auto& storage =
            getOrCreateStorage<T>();


        storage.add(
            entity,
            std::move(component)
        );


        signatures_.add(
            entity,
            TypeRegistry::id<T>()
        );
    }


    auto addRaw(
        Entity entity,
        TypeID type,
        void* component
    ) -> void;


    template<typename T>
    auto remove(
        Entity entity
    ) -> void
    {
        auto* storage =
            findStorage<T>();


        if (storage == nullptr)
        {
            return;
        }


        storage->remove(entity);


        signatures_.remove(
            entity,
            TypeRegistry::id<T>()
        );
    }


    auto remove(
        Entity entity,
        TypeID type
    ) -> void;


    template<typename T>
    [[nodiscard]]
    auto has(
        Entity entity
    ) const -> bool
    {
        const auto* storage =
            findStorage<T>();


        if (storage == nullptr)
        {
            return false;
        }


        return storage->contains(entity);
    }


    template<typename T>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> T&
    {
        auto* storage =
            findStorage<T>();


        assert(
            storage != nullptr
        );


        return storage->get(entity);
    }


    auto removeEntity(
        Entity entity
    ) -> void;


    [[nodiscard]]
    auto storages() const
        -> const StorageMap&;


    [[nodiscard]]
    auto getRaw(
        TypeID type,
        Entity entity
    )
        -> void*;


private:

    template<typename T>
    [[nodiscard]]
    auto findStorage()
        -> Storage<T>*
    {
        const auto iterator =
            storages_.find(
                TypeRegistry::id<T>()
            );


        if (iterator == storages_.end())
        {
            return nullptr;
        }


        return static_cast<
            Storage<T>*
        >(
            iterator->second.get()
        );
    }


    template<typename T>
    [[nodiscard]]
    auto findStorage() const
        -> const Storage<T>*
    {
        const auto iterator =
            storages_.find(
                TypeRegistry::id<T>()
            );


        if (iterator == storages_.end())
        {
            return nullptr;
        }


        return static_cast<
            const Storage<T>*
        >(
            iterator->second.get()
        );
    }


    template<typename T>
    auto getOrCreateStorage()
        -> Storage<T>&
    {
        if (auto* storage = findStorage<T>())
        {
            return *storage;
        }


        auto storage =
            std::make_unique<
                Storage<T>
            >();


        auto* result =
            storage.get();


        storages_.emplace(
            TypeRegistry::id<T>(),
            std::move(storage)
        );


        return *result;
    }


    EntitySignatures& signatures_;


    std::unordered_map<
        TypeID,
        std::unique_ptr<IStorage>
    > storages_;
};


}
