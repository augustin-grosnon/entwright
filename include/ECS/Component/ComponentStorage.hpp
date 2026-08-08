#pragma once

#include "ECS/Core/Types.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Storage/IStorage.hpp"

#include <cassert>
#include <cstddef>
#include <vector>


namespace ECS
{


template<typename T>
class ComponentStorage final :
    public IStorage
{
public:

    [[nodiscard]]
    auto contains(
        Entity entity
    ) const -> bool override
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


        return denseEntities_[index] == entity;
    }


    void add(
        Entity entity,
        T component
    )
    {
        if (contains(entity))
        {
            return;
        }


        ensureSparseSize(entity);


        sparse_[entity.id] =
            static_cast<EntityID>(
                denseEntities_.size()
            );


        denseEntities_.push_back(entity);

        denseComponents_.push_back(
            std::move(component)
        );
    }


    void remove(
        Entity entity
    ) override
    {
        if (!contains(entity))
        {
            return;
        }


        const auto index =
            sparse_[entity.id];


        const auto last =
            denseEntities_.size() - 1;


        if (index != last)
        {
            denseEntities_[index] =
                denseEntities_[last];


            denseComponents_[index] =
                std::move(
                    denseComponents_[last]
                );


            sparse_[
                denseEntities_[index].id
            ] = index;
        }


        denseEntities_.pop_back();

        denseComponents_.pop_back();


        sparse_[entity.id] =
            invalidIndex;
    }


    auto get(
        Entity entity
    ) -> T&
    {
        assert(contains(entity));

        return denseComponents_[
            sparse_[entity.id]
        ];
    }


    auto get(
        Entity entity
    ) const -> const T&
    {
        assert(contains(entity));

        return denseComponents_[
            sparse_[entity.id]
        ];
    }


    [[nodiscard]]
    auto entities() const
        -> const std::vector<Entity>& override
    {
        return denseEntities_;
    }


    [[nodiscard]]
    auto size() const
        -> std::size_t override
    {
        return denseEntities_.size();
    }


    [[nodiscard]]
    auto getRaw(
        Entity entity
    )
        -> void* override
    {
        return &get(entity);
    }


private:

    void ensureSparseSize(
        Entity entity
    )
    {
        if (entity.id >= sparse_.size())
        {
            sparse_.resize( // ? should we resize with `*1.5` or similar usual increase schema?
                entity.id + 1,
                invalidIndex
            );
        }
    }


    static constexpr EntityID invalidIndex =
        static_cast<EntityID>(-1);


    std::vector<EntityID> sparse_;

    std::vector<Entity> denseEntities_;

    std::vector<T> denseComponents_;
};


}
