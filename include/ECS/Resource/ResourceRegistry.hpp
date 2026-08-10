#pragma once

#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Resource/IResource.hpp"
#include "ECS/Resource/Resource.hpp"
#include "ECS/Resource/ResourceHolder.hpp"

#include <cassert>
#include <cstddef>
#include <memory>
#include <unordered_map>
#include <utility>


namespace ECS
{


class ResourceRegistry
{
private:

    using ResourceMap =
        std::unordered_map<
            TypeID,
            std::unique_ptr<IResource>
        >;


public:

    ResourceRegistry() = default;

    ResourceRegistry(
        const ResourceRegistry&
    ) = delete;

    ResourceRegistry(
        ResourceRegistry&&
    ) noexcept = default;

    auto operator=(
        const ResourceRegistry&
    ) -> ResourceRegistry& = delete;

    auto operator=(
        ResourceRegistry&&
    ) noexcept -> ResourceRegistry& = default;

    ~ResourceRegistry() = default;


    template<Resource T, typename... Args>
    auto add(
        Args&&... args
    ) -> T&
    {
        const auto id =
            TypeRegistry::id<T>();


        assert(
            !resources_.contains(id)
            &&
            "Resource is already registered"
        );


        auto resource =
            std::make_unique<
                ResourceHolder<T>
            >(
                std::forward<Args>(args)...
            );


        auto* result =
            static_cast<
                ResourceHolder<T>*
            >(
                resource.get()
            );


        resources_.emplace(
            id,
            std::move(resource)
        );


        return result->get();
    }


    template<Resource T>
    auto add( // * we might be able to merge both adds at least partially since the approach is similar
        T resource
    ) -> T&
    {
        const auto id =
            TypeRegistry::id<T>();


        assert(
            !resources_.contains(id)
            &&
            "Resource is already registered"
        );


        auto holder =
            std::make_unique<
                ResourceHolder<T>
            >(
                std::move(resource)
            );


        auto* result =
            holder.get();


        resources_.emplace(
            id,
            std::move(holder)
        );


        return result->get();
    }


    template<Resource T>
    auto remove() -> void
    {
        resources_.erase(
            TypeRegistry::id<T>()
        );
    }


    template<Resource T>
    [[nodiscard]]
    auto has() const -> bool
    {
        return resources_.contains(
            TypeRegistry::id<T>()
        );
    }


    template<Resource T>
    [[nodiscard]]
    auto get() -> T&
    {
        const auto iterator =
            resources_.find(
                TypeRegistry::id<T>()
            );


        assert(
            iterator != resources_.end()
            &&
            "Requested resource is not registered"
        );


        auto* holder =
            static_cast<
                ResourceHolder<T>*
            >(
                iterator->second.get()
            );


        return holder->get();
    }


    template<Resource T>
    [[nodiscard]]
    auto get() const -> const T&
    {
        const auto iterator =
            resources_.find(
                TypeRegistry::id<T>()
            );


        assert(
            iterator != resources_.end()
            &&
            "Requested resource is not registered"
        );


        const auto* holder =
            static_cast<
                const ResourceHolder<T>*
            >(
                iterator->second.get()
            );


        return holder->get();
    }


    template<Resource T>
    [[nodiscard]]
    auto tryGet() -> T*
    {
        const auto iterator =
            resources_.find(
                TypeRegistry::id<T>()
            );


        if (iterator == resources_.end())
        {
            return nullptr;
        }


        auto* holder =
            static_cast<
                ResourceHolder<T>*
            >(
                iterator->second.get()
            );


        return &holder->get();
    }


    template<Resource T>
    [[nodiscard]]
    auto tryGet() const -> const T*
    {
        const auto iterator =
            resources_.find(
                TypeRegistry::id<T>()
            );


        if (iterator == resources_.end())
        {
            return nullptr;
        }


        const auto* holder =
            static_cast<
                const ResourceHolder<T>*
            >(
                iterator->second.get()
            );


        return &holder->get();
    }


    [[nodiscard]]
    auto size() const
        -> std::size_t;


private:

    ResourceMap resources_;
};


}
