#pragma once

#include "ECS/Component/Component.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Core/Types.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Storage/IStorage.hpp"

#include <array>
#include <cassert>
#include <cstddef>
#include <limits>
#include <memory>
#include <utility>
#include <vector>


namespace ECS
{


template<Component Component>
class Storage final :
    public IStorage
{
private:

    static constexpr std::size_t PageSize = 4096;

    static constexpr std::size_t InvalidIndex =
        std::numeric_limits<std::size_t>::max();


    using SparsePage =
        std::array<
            std::size_t,
            PageSize
        >;


public:

    auto add(
        Entity entity,
        Component component
    ) -> void
    {
        assert(
            !contains(entity)
            &&
            "Entity already has this component"
        );


        setSparse(
            entity.id,
            entities_.size()
        );


        entities_.push_back(
            entity
        );


        components_.push_back(
            std::move(component)
        );
    }


    auto replace(
        Entity entity,
        Component component
    ) -> void
    {
        assert(
            contains(entity)
        );


        components_[indexOf(entity)] =
            std::move(component);
    }


    [[nodiscard]]
    auto type() const
        -> TypeID override
    {
        return TypeRegistry::id<Component>();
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
            indexOf(entity);


        const auto last =
            entities_.size() - 1;


        if (index != last)
        {
            const auto movedEntity =
                entities_.back();


            entities_[index] =
                movedEntity;


            components_[index] =
                std::move(
                    components_.back()
                );


            setSparse(
                movedEntity.id,
                index
            );
        }


        entities_.pop_back();

        components_.pop_back();


        setSparse(
            entity.id,
            InvalidIndex
        );
    }


    [[nodiscard]]
    auto contains(
        Entity entity
    ) const
        -> bool override
    {
        const auto index =
            sparseIndex(entity.id);


        if (index == InvalidIndex)
        {
            return false;
        }


        return
            index < entities_.size()
            &&
            entities_[index] == entity;
    }


    [[nodiscard]]
    auto get(
        Entity entity
    ) -> Component&
    {
        assert(
            contains(entity)
        );


        return components_[
            indexOf(entity)
        ];
    }


    [[nodiscard]]
    auto get(
        Entity entity
    ) const -> const Component&
    {
        assert(
            contains(entity)
        );


        return components_[
            indexOf(entity)
        ];
    }


    [[nodiscard]]
    auto getRaw(
        Entity entity
    ) -> void* override
    {
        if (!contains(entity))
        {
            return nullptr;
        }


        return &get(entity);
    }


    [[nodiscard]]
    auto getRaw(
        Entity entity
    ) const -> const void* override
    {
        if (!contains(entity))
        {
            return nullptr;
        }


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

    [[nodiscard]]
    auto pageIndex(
        EntityID id
    ) const
        -> std::size_t
    {
        return id / PageSize;
    }


    [[nodiscard]]
    auto offset(
        EntityID id
    ) const
        -> std::size_t
    {
        return id % PageSize;
    }


    [[nodiscard]]
    auto sparseIndex(
        EntityID id
    ) const
        -> std::size_t
    {
        const auto page =
            pageIndex(id);


        if (page >= sparse_.size())
        {
            return InvalidIndex;
        }


        if (!sparse_[page])
        {
            return InvalidIndex;
        }


        return (*sparse_[page])[offset(id)];
    }


    auto setSparse(
        EntityID id,
        std::size_t index
    ) -> void
    {
        const auto page =
            pageIndex(id);


        if (page >= sparse_.size())
        {
            sparse_.resize(
                page + 1
            );
        }


        if (!sparse_[page])
        {
            sparse_[page] =
                std::make_unique<SparsePage>();


            sparse_[page]->fill(
                InvalidIndex
            );
        }


        (*sparse_[page])[offset(id)] =
            index;
    }


    [[nodiscard]]
    auto indexOf(
        Entity entity
    ) const
        -> std::size_t
    {
        const auto index =
            sparseIndex(entity.id);


        assert(
            index != InvalidIndex
            &&
            index < entities_.size()
            &&
            entities_[index] == entity
        );


        return index;
    }


    std::vector<
        std::unique_ptr<SparsePage>
    > sparse_;

    std::vector<Entity> entities_;

    std::vector<Component> components_;
};


}
