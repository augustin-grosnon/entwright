#include "ECS/Entity/Entity.hpp"
#include "ECS/Relationship/RelationshipManager.hpp"

#include <gtest/gtest.h>

#include <algorithm>


namespace
{


TEST(
    RelationshipManagerTest,
    ChildCanBeAssignedToParent
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity parent{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity child{
        .id = 2,
        .generation = 0
    };

    relationships.setParent(
        child,
        parent
    );

    ASSERT_TRUE(
        relationships.hasParent(child)
    );

    EXPECT_EQ(
        relationships.parent(child),
        parent
    );

    EXPECT_TRUE(
        relationships.hasChildren(parent)
    );

    EXPECT_NE(
        std::ranges::find(
            relationships.children(parent),
            child
        ),
        relationships.children(parent).end()
    );
}


TEST(
    RelationshipManagerTest,
    ChildCanBeDetached
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity parent{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity child{
        .id = 2,
        .generation = 0
    };

    relationships.setParent(
        child,
        parent
    );

    relationships.detach(
        child
    );

    EXPECT_FALSE(
        relationships.hasParent(child)
    );

    EXPECT_FALSE(
        relationships.hasChildren(parent)
    );

    EXPECT_TRUE(
        relationships.children(parent).empty()
    );
}


TEST(
    RelationshipManagerTest,
    ChildCanChangeParent
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity firstParent{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity secondParent{
        .id = 2,
        .generation = 0
    };

    const ECS::Entity child{
        .id = 3,
        .generation = 0
    };

    relationships.setParent(
        child,
        firstParent
    );

    relationships.setParent(
        child,
        secondParent
    );

    EXPECT_EQ(
        relationships.parent(child),
        secondParent
    );

    EXPECT_TRUE(
        relationships.children(firstParent).empty()
    );

    EXPECT_EQ(
        relationships.children(secondParent).size(),
        1
    );

    EXPECT_EQ(
        relationships.children(secondParent).front(),
        child
    );
}


// TEST(
//     RelationshipManagerTest,
//     EntityCannotBeItsOwnParent
// )
// {
//     ECS::RelationshipManager relationships;

//     const ECS::Entity entity{
//         .id = 1,
//         .generation = 0
//     };

//     relationships.setParent(
//         entity,
//         entity
//     );

//     EXPECT_FALSE(
//         relationships.hasParent(entity)
//     );
// }


// TEST(
//     RelationshipManagerTest,
//     RelationshipCannotCreateCycle
// )
// {
//     ECS::RelationshipManager relationships;

//     const ECS::Entity first{
//         .id = 1,
//         .generation = 0
//     };

//     const ECS::Entity second{
//         .id = 2,
//         .generation = 0
//     };

//     const ECS::Entity third{
//         .id = 3,
//         .generation = 0
//     };

//     relationships.setParent(
//         second,
//         first
//     );

//     relationships.setParent(
//         third,
//         second
//     );

//     relationships.setParent(
//         first,
//         third
//     );

//     EXPECT_FALSE(
//         relationships.parent(first).has_value()
//     );

//     EXPECT_EQ(
//         relationships.parent(second),
//         first
//     );

//     EXPECT_EQ(
//         relationships.parent(third),
//         second
//     );
// }


TEST(
    RelationshipManagerTest,
    RemovingParentDetachesItsChildren
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity parent{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity firstChild{
        .id = 2,
        .generation = 0
    };

    const ECS::Entity secondChild{
        .id = 3,
        .generation = 0
    };

    relationships.setParent(
        firstChild,
        parent
    );

    relationships.setParent(
        secondChild,
        parent
    );

    relationships.remove(
        parent
    );

    EXPECT_FALSE(
        relationships.hasChildren(parent)
    );

    EXPECT_FALSE(
        relationships.hasParent(firstChild)
    );

    EXPECT_FALSE(
        relationships.hasParent(secondChild)
    );
}


TEST(
    RelationshipManagerTest,
    RemovingChildRemovesParentReference
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity parent{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity child{
        .id = 2,
        .generation = 0
    };

    relationships.setParent(
        child,
        parent
    );

    relationships.remove(
        child
    );

    EXPECT_FALSE(
        relationships.hasParent(child)
    );

    EXPECT_FALSE(
        relationships.hasChildren(parent)
    );
}


TEST(
    RelationshipManagerTest,
    UnknownEntityHasNoRelationships
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity entity{
        .id = 42,
        .generation = 7
    };

    EXPECT_FALSE(
        relationships.hasParent(entity)
    );

    EXPECT_FALSE(
        relationships.hasChildren(entity)
    );

    EXPECT_FALSE(
        relationships.parent(entity).has_value()
    );

    EXPECT_TRUE(
        relationships.children(entity).empty()
    );
}


TEST(
    RelationshipManagerTest,
    SettingSameParentTwiceDoesNotDuplicateChild
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity parent{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity child{
        .id = 2,
        .generation = 0
    };

    relationships.setParent(
        child,
        parent
    );

    relationships.setParent(
        child,
        parent
    );

    EXPECT_EQ(
        relationships.parent(child),
        parent
    );

    EXPECT_EQ(
        relationships.children(parent).size(),
        1
    );

    EXPECT_EQ(
        relationships.children(parent).front(),
        child
    );
}


TEST(
    RelationshipManagerTest,
    RemovingUnknownEntityIsSafe
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity entity{
        .id = 42,
        .generation = 7
    };

    EXPECT_NO_THROW(
        relationships.remove(entity)
    );
}


TEST(
    RelationshipManagerTest,
    DetachingUnknownEntityIsSafe
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity entity{
        .id = 42,
        .generation = 7
    };

    EXPECT_NO_THROW(
        relationships.detach(entity)
    );
}


TEST(
    RelationshipManagerTest,
    RemovingChildPreservesOtherChildren
)
{
    ECS::RelationshipManager relationships;

    const ECS::Entity parent{
        .id = 1,
        .generation = 0
    };

    const ECS::Entity firstChild{
        .id = 2,
        .generation = 0
    };

    const ECS::Entity secondChild{
        .id = 3,
        .generation = 0
    };

    relationships.setParent(
        firstChild,
        parent
    );

    relationships.setParent(
        secondChild,
        parent
    );

    relationships.remove(
        firstChild
    );

    EXPECT_FALSE(
        relationships.hasParent(firstChild)
    );

    EXPECT_TRUE(
        relationships.hasParent(secondChild)
    );

    EXPECT_EQ(
        relationships.children(parent).size(),
        1
    );

    EXPECT_EQ(
        relationships.children(parent).front(),
        secondChild
    );
}


}
