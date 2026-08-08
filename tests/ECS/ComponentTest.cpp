#include "ECS/Core/TypeRegistry.hpp"

#include <gtest/gtest.h>


namespace
{


struct Position
{
    float x;
    float y;
};


struct Velocity
{
    float x;
    float y;
};


TEST(
    TypeRegistryTest,
    SameTypeAlwaysHasSameID
)
{
    const auto first =
        ECS::TypeRegistry::id<Position>();

    const auto second =
        ECS::TypeRegistry::id<Position>();

    EXPECT_EQ(
        first,
        second
    );
}


TEST(
    TypeRegistryTest,
    DifferentTypesHaveDifferentIDs
)
{
    const auto position =
        ECS::TypeRegistry::id<Position>();

    const auto velocity =
        ECS::TypeRegistry::id<Velocity>();

    EXPECT_NE(
        position,
        velocity
    );
}


TEST(
    TypeRegistryTest,
    TypeInfoMatchesRegisteredType
)
{
    const auto& info =
        ECS::TypeRegistry::info<Position>();

    EXPECT_EQ(
        info.id,
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_EQ(
        info.size,
        sizeof(Position)
    );

    EXPECT_EQ(
        info.alignment,
        alignof(Position)
    );
}


}
