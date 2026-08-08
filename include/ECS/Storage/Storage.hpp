#pragma once

#include "Core/Types.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Storage/IStorage.hpp"

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>


namespace ECS
{


template<typename T>
class Storage final :
    public IStorage
{
public:

    auto add(
        Entity entity,
        T component
    ) -> void
    {
        if (contains(entity))
        {
            return;
        }


        ensureSparseSize(entity);


        sparse_[entity.id] =
            static_cast<EntityID>(
                entities_.size()
            );


        entities_.push_back(entity);

        components_.push_back(
            std::move(component)
        );
    }


    auto addRaw(
        Entity entity,
        void* component
    ) -> void override
    {
        add(
            entity,
            std::move(
                *static_cast<T*>(component)
            )
        );
    }


    [[nodiscard]]
    auto type() const
        -> TypeID override
    {
        return TypeRegistry::id<T>();
    }


    auto remove(
        Entity entity
    ) -> void override
    {
        if (!contains(entity))
        {
            return;
        }


        const auto index =
            sparse_[entity.id];


        const auto last =
            entities_.size() - 1;


        if (index != last)
        {
            entities_[index] =
                entities_[last];


            components_[index] =
                std::move(
                    components_[last]
                );


            sparse_[
                entities_[index].id
            ] = index;
        }


        entities_.pop_back();

        components_.pop_back();


        sparse_[entity.id] =
            invalidIndex;
    }


    [[nodiscard]]
    auto contains(
        Entity entity
    ) const
        -> bool override
    {
        if (entity.id >= sparse_.size())
        {
            return false;
        }


        const auto index =
            sparse_[entity.id];


        if (index == invalidIndex)
        {
            return false;
        }


        return entities_[index] == entity;
    }


    [[nodiscard]]
    auto get(
        Entity entity
    ) -> T&
    {
        assert(contains(entity));

        return components_[
            sparse_[entity.id]
        ];
    }


    [[nodiscard]]
    auto get(
        Entity entity
    ) const -> const T&
    {
        assert(contains(entity));

        return components_[
            sparse_[entity.id]
        ];
    }


    [[nodiscard]]
    auto getRaw(
        Entity entity
    ) -> void* override
    {
        return &get(entity);
    }


    [[nodiscard]]
    auto getRaw(
        Entity entity
    ) const -> const void* override
    {
        return &get(entity);
    }


    [[nodiscard]]
    auto entities() const
        -> const std::vector<Entity>& override
    {
        return entities_;
    }


    [[nodiscard]]
    auto size() const
        -> std::size_t override
    {
        return entities_.size();
    }


private:

    auto ensureSparseSize(
        Entity entity
    ) -> void
    {
        if (entity.id >= sparse_.size())
        {
            sparse_.resize(
                entity.id + 1,
                invalidIndex
            );
        }
    }


    static constexpr EntityID invalidIndex =
        static_cast<EntityID>(-1);


    std::vector<EntityID> sparse_;

    std::vector<Entity> entities_;

    std::vector<T> components_;
};


}
