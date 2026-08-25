#include "ECS/Relationship/RelationshipManager.hpp"
#include "ECS/Entity/Entity.hpp"

#include <algorithm>
#include <cassert>
#include <optional>
#include <vector>


namespace ECS
{


auto RelationshipManager::setParent(
    Entity child,
    Entity parent
) -> void
{
    assert(
        child != parent
        &&
        "Entity cannot be its own parent"
    );


    if (child == parent)
    {
        return;
    }


    const auto createsCycle =
        wouldCreateCycle(
            child,
            parent
        );


    assert(
        !createsCycle
        &&
        "Parent relationship would create a cycle"
    );


    if (createsCycle)
    {
        return;
    }


    const auto childIterator =
        relationships_.find(
            child
        );


    if (
        childIterator != relationships_.end()
        &&
        childIterator->second.parent ==
            std::optional<Entity>{parent}
    )
    {
        return;
    }


    if (
        childIterator != relationships_.end()
        &&
        childIterator->second.parent.has_value()
    )
    {
        removeChildReference(
            *childIterator->second.parent,
            child
        );
    }


    relationships_[child].parent =
        parent;


    relationships_[parent]
        .children
        .push_back(
            child
        );
}


auto RelationshipManager::detach(
    Entity child
) -> void
{
    const auto iterator =
        relationships_.find(
            child
        );


    if (iterator == relationships_.end())
    {
        return;
    }


    if (
        iterator->second.parent.has_value()
    )
    {
        removeChildReference(
            *iterator->second.parent,
            child
        );


        iterator->second.parent =
            std::nullopt;
    }
}


auto RelationshipManager::remove(
    Entity entity
) -> void
{
    const auto iterator =
        relationships_.find(
            entity
        );


    if (iterator == relationships_.end())
    {
        return;
    }


    if (
        iterator->second.parent.has_value()
    )
    {
        removeChildReference(
            *iterator->second.parent,
            entity
        );
    }


    for (
        const auto child :
        iterator->second.children
    )
    {
        auto childIterator =
            relationships_.find(
                child
            );


        if (
            childIterator !=
            relationships_.end()
        )
        {
            childIterator->second.parent =
                std::nullopt;
        }
    }


    relationships_.erase(
        iterator
    );
}


auto RelationshipManager::parent(
    Entity entity
) const -> std::optional<Entity>
{
    const auto iterator =
        relationships_.find(
            entity
        );


    if (iterator == relationships_.end())
    {
        return std::nullopt;
    }


    return iterator->second.parent;
}


auto RelationshipManager::children(
    Entity entity
) const -> const std::vector<Entity>&
{
    static const std::vector<Entity> empty;


    const auto iterator =
        relationships_.find(
            entity
        );


    if (iterator == relationships_.end())
    {
        return empty;
    }


    return iterator->second.children;
}


auto RelationshipManager::hasParent(
    Entity entity
) const -> bool
{
    return parent(entity).has_value();
}


auto RelationshipManager::hasChildren(
    Entity entity
) const -> bool
{
    const auto iterator =
        relationships_.find(
            entity
        );


    return
        iterator != relationships_.end()
        &&
        !iterator->second.children.empty();
}


auto RelationshipManager::wouldCreateCycle(
    Entity child,
    Entity parent
) const -> bool
{
    auto current =
        parent;


    while (true)
    {
        if (current == child)
        {
            return true;
        }


        const auto iterator =
            relationships_.find(
                current
            );


        if (iterator == relationships_.end())
        {
            return false;
        }


        if (
            !iterator->second.parent.has_value()
        )
        {
            return false;
        }


        current =
            *iterator->second.parent;
    }
}


auto RelationshipManager::removeChildReference(
    Entity parent,
    Entity child
) -> void
{
    const auto iterator =
        relationships_.find(
            parent
        );


    if (iterator == relationships_.end())
    {
        return;
    }


    auto& children =
        iterator->second.children;


    const auto childIterator =
        std::ranges::find(
            children,
            child
        );


    if (
        childIterator !=
        children.end()
    )
    {
        *childIterator =
            children.back();

        children.pop_back();
    }
}


}
