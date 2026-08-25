#pragma once

#include "ECS/Component/Component.hpp"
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


    template<Component Component>
    auto add(
        Entity entity,
        Component component
    ) -> void
    {
        auto& storage =
            getOrCreateStorage<Component>();


        storage.add(
            entity,
            std::move(component)
        );


        signatures_.add(
            entity,
            TypeRegistry::id<Component>()
        );
    }


    template<Component Component>
    auto replace(
        Entity entity,
        Component component
    ) -> void
    {
        auto* storage =
            findStorage<Component>();


        assert(
            storage != nullptr
        );


        if (storage == nullptr)
        {
            return;
        }


        if (!storage->contains(entity))
        {
            return;
        }


        storage->replace(
            entity,
            std::move(component)
        );
    }


    template<Component Component>
    auto remove(
        Entity entity
    ) -> void
    {
        auto* storage =
            findStorage<Component>();


        if (storage == nullptr)
        {
            return;
        }


        if (!storage->contains(entity))
        {
            return;
        }


        storage->remove(
            entity
        );


        signatures_.remove(
            entity,
            TypeRegistry::id<Component>()
        );
    }


    template<Component Component>
    [[nodiscard]]
    auto has(
        Entity entity
    ) const -> bool
    {
        const auto* storage =
            findStorage<Component>();


        if (storage == nullptr)
        {
            return false;
        }


        return storage->contains(entity);
    }


    template<Component Component>
    [[nodiscard]]
    auto get(
        Entity entity
    ) -> Component&
    {
        auto* storage =
            findStorage<Component>();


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

    template<Component Component>
    [[nodiscard]]
    auto findStorage()
        -> Storage<Component>*
    {
        const auto iterator =
            storages_.find(
                TypeRegistry::id<Component>()
            );


        if (iterator == storages_.end())
        {
            return nullptr;
        }


        return static_cast<
            Storage<Component>*
        >(
            iterator->second.get()
        );
    }


    template<Component Component>
    [[nodiscard]]
    auto findStorage() const
        -> const Storage<Component>*
    {
        const auto iterator =
            storages_.find(
                TypeRegistry::id<Component>()
            );


        if (iterator == storages_.end())
        {
            return nullptr;
        }


        return static_cast<
            const Storage<Component>*
        >(
            iterator->second.get()
        );
    }


    template<Component Component>
    auto getOrCreateStorage()
        -> Storage<Component>&
    {
        if (auto* storage = findStorage<Component>())
        {
            return *storage;
        }


        auto storage =
            std::make_unique<
                Storage<Component>
            >();


        auto* result =
            storage.get();


        storages_.emplace(
            TypeRegistry::id<Component>(),
            std::move(storage)
        );


        return *result;
    }


    EntitySignatures& signatures_;


    StorageMap storages_;
};


}
