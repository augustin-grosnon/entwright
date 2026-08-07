#pragma once

#include "ECS/ComponentStorageBase.hpp"

#include <cassert>
#include <vector>


namespace ECS
{


template<typename T>
class ComponentStorage final :
    public ComponentStorageBase
{
public:

    bool contains(
        Entity entity
    ) const override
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


    T& get(
        Entity entity
    )
    {
        assert(contains(entity));

        return denseComponents_[
            sparse_[entity.id]
        ];
    }


    const T& get(
        Entity entity
    ) const
    {
        assert(contains(entity));

        return denseComponents_[
            sparse_[entity.id]
        ];
    }


    const std::vector<Entity>& entities() const
    {
        return denseEntities_;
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
