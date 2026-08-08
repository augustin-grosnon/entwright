#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntitySignatures.hpp"

#include <gtest/gtest.h>


namespace
{


struct Position
{
};


struct Velocity
{
};


struct Health
{
};


TEST(
    ComponentMaskTest,
    StartsWithAllBitsCleared
)
{
    ECS::ComponentMask mask;

    EXPECT_FALSE(
        mask.test(
            ECS::TypeRegistry::id<Position>()
        )
    );

    EXPECT_FALSE(
        mask.test(
            ECS::TypeRegistry::id<Velocity>()
        )
    );

    EXPECT_FALSE(
        mask.test(
            ECS::TypeRegistry::id<Health>()
        )
    );
}


TEST(
    ComponentMaskTest,
    SetMarksTypeAsPresent
)
{
    ECS::ComponentMask mask;

    const auto position =
        ECS::TypeRegistry::id<Position>();

    mask.set(
        position
    );

    EXPECT_TRUE(
        mask.test(position)
    );
}


TEST(
    ComponentMaskTest,
    ResetMarksTypeAsAbsent
)
{
    ECS::ComponentMask mask;

    const auto position =
        ECS::TypeRegistry::id<Position>();

    mask.set(
        position
    );

    ASSERT_TRUE(
        mask.test(position)
    );

    mask.reset(
        position
    );

    EXPECT_FALSE(
        mask.test(position)
    );
}


TEST(
    ComponentMaskTest,
    ResetDoesNothingToOtherTypes
)
{
    ECS::ComponentMask mask;

    const auto position =
        ECS::TypeRegistry::id<Position>();

    const auto velocity =
        ECS::TypeRegistry::id<Velocity>();

    mask.set(
        position
    );

    mask.set(
        velocity
    );

    mask.reset(
        position
    );

    EXPECT_FALSE(
        mask.test(position)
    );

    EXPECT_TRUE(
        mask.test(velocity)
    );
}


TEST(
    ComponentMaskTest,
    ContainsRequiredComponents
)
{
    ECS::ComponentMask mask;
    ECS::ComponentMask required;

    mask.set(
        ECS::TypeRegistry::id<Position>()
    );

    mask.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_TRUE(
        mask.contains(required)
    );
}


TEST(
    ComponentMaskTest,
    DoesNotContainMissingComponents
)
{
    ECS::ComponentMask mask;
    ECS::ComponentMask required;

    mask.set(
        ECS::TypeRegistry::id<Position>()
    );

    required.set(
        ECS::TypeRegistry::id<Health>()
    );

    EXPECT_FALSE(
        mask.contains(required)
    );
}


TEST(
    ComponentMaskTest,
    ContainsReturnsTrueForEqualMasks
)
{
    ECS::ComponentMask first;
    ECS::ComponentMask second;

    first.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_TRUE(
        first.contains(second)
    );

    EXPECT_TRUE(
        second.contains(first)
    );
}


TEST(
    ComponentMaskTest,
    ContainsReturnsTrueForEmptyMask
)
{
    ECS::ComponentMask mask;
    ECS::ComponentMask empty;

    mask.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_TRUE(
        mask.contains(empty)
    );
}


TEST(
    ComponentMaskTest,
    DetectsIntersection
)
{
    ECS::ComponentMask first;
    ECS::ComponentMask second;

    first.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_TRUE(
        first.intersects(second)
    );
}


TEST(
    ComponentMaskTest,
    DetectsNoIntersection
)
{
    ECS::ComponentMask first;
    ECS::ComponentMask second;

    first.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_FALSE(
        first.intersects(second)
    );
}


TEST(
    ComponentMaskTest,
    EqualityIsValueBased
)
{
    ECS::ComponentMask first;
    ECS::ComponentMask second;

    first.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_EQ(
        first,
        second
    );
}


TEST(
    ComponentMaskTest,
    DifferentMasksAreNotEqual
)
{
    ECS::ComponentMask first;
    ECS::ComponentMask second;

    first.set(
        ECS::TypeRegistry::id<Position>()
    );

    second.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_NE(
        first,
        second
    );
}


TEST(
    ComponentMaskTest,
    MultipleTypesCanBeStored
)
{
    ECS::ComponentMask mask;

    const auto position =
        ECS::TypeRegistry::id<Position>();

    const auto velocity =
        ECS::TypeRegistry::id<Velocity>();

    const auto health =
        ECS::TypeRegistry::id<Health>();

    mask.set(position);
    mask.set(velocity);
    mask.set(health);

    EXPECT_TRUE(
        mask.test(position)
    );

    EXPECT_TRUE(
        mask.test(velocity)
    );

    EXPECT_TRUE(
        mask.test(health)
    );
}


TEST(
    EntitySignaturesTest,
    TracksComponentTypesPerEntity
)
{
    ECS::EntitySignatures signatures;

    const ECS::Entity entity{
        .id = 0,
        .generation = 0
    };

    const auto position =
        ECS::TypeRegistry::id<Position>();

    signatures.add(
        entity,
        position
    );

    EXPECT_TRUE(
        signatures.has(
            entity,
            position
        )
    );

    EXPECT_TRUE(
        signatures.get(
            entity
        ).test(position)
    );
}


TEST(
    EntitySignaturesTest,
    RemovingComponentUpdatesSignature
)
{
    ECS::EntitySignatures signatures;

    const ECS::Entity entity{
        .id = 0,
        .generation = 0
    };

    const auto position =
        ECS::TypeRegistry::id<Position>();

    signatures.add(
        entity,
        position
    );

    signatures.remove(
        entity,
        position
    );

    EXPECT_FALSE(
        signatures.has(
            entity,
            position
        )
    );

    EXPECT_FALSE(
        signatures.get(
            entity
        ).test(position)
    );
}


TEST(
    EntitySignaturesTest,
    RemovingEntityClearsSignature
)
{
    ECS::EntitySignatures signatures;

    const ECS::Entity entity{
        .id = 0,
        .generation = 0
    };

    signatures.add(
        entity,
        ECS::TypeRegistry::id<Position>()
    );

    signatures.add(
        entity,
        ECS::TypeRegistry::id<Velocity>()
    );

    signatures.remove(
        entity
    );

    EXPECT_FALSE(
        signatures.has(
            entity,
            ECS::TypeRegistry::id<Position>()
        )
    );

    EXPECT_FALSE(
        signatures.has(
            entity,
            ECS::TypeRegistry::id<Velocity>()
        )
    );
}


}
