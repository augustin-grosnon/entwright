#include "ECS/Query/QueryPlan.hpp"

#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Scene/Layer.hpp"
#include "ECS/Scene/SceneHandle.hpp"

#include <gtest/gtest.h>
#include <optional>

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

class MockQueryAccess final : public ECS::QueryAccess
{
public:

    [[nodiscard]]
    auto signature(
        ECS::Entity /*entity*/
    ) const -> const ECS::ComponentMask& override
    {
        return signatureValue;
    }

    auto getComponent(
        ECS::Entity /*entity*/, ECS::TypeID /*type*/
    ) -> void* override
    {
        return nullptr;
    }

    [[nodiscard]]
    auto scene(
        ECS::Entity /*entity*/
    ) const -> std::optional<ECS::SceneHandle> override
    {
        return sceneValue;
    }

    [[nodiscard]]
    auto layer(
        ECS::Entity /*entity*/
    ) const -> ECS::LayerID override
    {
        return layerValue;
    }

    [[nodiscard]]
    auto parent(
        ECS::Entity /*entity*/
    ) const -> std::optional<ECS::Entity> override
    {
        return parentValue;
    }

    [[nodiscard]]
    auto hasChildren(
        ECS::Entity /*entity*/
    ) const -> bool override
    {
        return hasChildrenValue;
    }

    ECS::ComponentMask signatureValue;

    std::optional<ECS::SceneHandle> sceneValue;

    ECS::LayerID layerValue{};

    std::optional<ECS::Entity> parentValue;

    bool hasChildrenValue = false;
};

TEST(
    QueryPlanTest, RequiredComponentsMustBePresent
)
{
    ECS::ComponentMask required;

    required.set(ECS::TypeRegistry::id<Position>());

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = required,
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::None,
        .parent = {}}};

    ECS::ComponentMask signature;

    signature.set(ECS::TypeRegistry::id<Position>());

    EXPECT_TRUE(plan.matches(signature));
}

TEST(
    QueryPlanTest, MissingRequiredComponentDoesNotMatch
)
{
    ECS::ComponentMask required;

    required.set(ECS::TypeRegistry::id<Position>());

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = required,
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::None,
        .parent = {}}};

    ECS::ComponentMask signature;

    signature.set(ECS::TypeRegistry::id<Velocity>());

    EXPECT_FALSE(plan.matches(signature));
}

TEST(
    QueryPlanTest, ExcludedComponentPreventsMatch
)
{
    ECS::ComponentMask required;
    ECS::ComponentMask excluded;

    required.set(ECS::TypeRegistry::id<Position>());

    excluded.set(ECS::TypeRegistry::id<Velocity>());

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = required,
        .excluded = excluded,
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::None,
        .parent = {}}};

    ECS::ComponentMask signature;

    signature.set(ECS::TypeRegistry::id<Position>());

    signature.set(ECS::TypeRegistry::id<Velocity>());

    EXPECT_FALSE(plan.matches(signature));
}

TEST(
    QueryPlanTest, AdditionalComponentsAreAllowed
)
{
    ECS::ComponentMask required;

    required.set(ECS::TypeRegistry::id<Position>());

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = required,
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::None,
        .parent = {}}};

    ECS::ComponentMask signature;

    signature.set(ECS::TypeRegistry::id<Position>());

    signature.set(ECS::TypeRegistry::id<Velocity>());

    EXPECT_TRUE(plan.matches(signature));
}

TEST(
    QueryPlanTest, OptionalComponentsDoNotAffectSignatureMatching
)
{
    ECS::ComponentMask required;
    ECS::ComponentMask optional;

    required.set(ECS::TypeRegistry::id<Position>());

    optional.set(ECS::TypeRegistry::id<Health>());

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = required,
        .excluded = {},
        .optional = optional,
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::None,
        .parent = {}}};

    ECS::ComponentMask withoutOptional;

    withoutOptional.set(ECS::TypeRegistry::id<Position>());

    ECS::ComponentMask withOptional;

    withOptional.set(ECS::TypeRegistry::id<Position>());

    withOptional.set(ECS::TypeRegistry::id<Health>());

    EXPECT_TRUE(plan.matches(withoutOptional));

    EXPECT_TRUE(plan.matches(withOptional));
}

TEST(
    QueryPlanTest, WithParentRequiresParent
)
{
    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = {},
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::WithParent,
        .parent = {}}};

    MockQueryAccess access;

    const ECS::Entity entity{.id = 1, .generation = 0};

    access.parentValue = ECS::Entity{.id = 2, .generation = 0};

    EXPECT_TRUE(plan.matches(access, entity, {}));

    access.parentValue.reset();

    EXPECT_FALSE(plan.matches(access, entity, {}));
}

TEST(
    QueryPlanTest, WithoutParentRequiresNoParent
)
{
    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = {},
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::WithoutParent,
        .parent = {}}};

    MockQueryAccess access;

    const ECS::Entity entity{.id = 1, .generation = 0};

    EXPECT_TRUE(plan.matches(access, entity, {}));

    access.parentValue = ECS::Entity{.id = 2, .generation = 0};

    EXPECT_FALSE(plan.matches(access, entity, {}));
}

TEST(
    QueryPlanTest, WithChildrenRequiresAtLeastOneChild
)
{
    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = {},
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::WithChildren,
        .parent = {}}};

    MockQueryAccess access;

    const ECS::Entity entity{.id = 1, .generation = 0};

    EXPECT_FALSE(plan.matches(access, entity, {}));

    access.hasChildrenValue = true;

    EXPECT_TRUE(plan.matches(access, entity, {}));
}

TEST(
    QueryPlanTest, OnlyChildOfRequiresMatchingParent
)
{
    const ECS::Entity parent{.id = 10, .generation = 0};

    const ECS::Entity otherParent{.id = 20, .generation = 0};

    const ECS::Entity child{.id = 30, .generation = 0};

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = {},
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::OnlyChildOf,
        .parent = parent}};

    MockQueryAccess access;

    access.parentValue = parent;

    EXPECT_TRUE(plan.matches(access, child, {}));

    access.parentValue = otherParent;

    EXPECT_FALSE(plan.matches(access, child, {}));

    access.parentValue.reset();

    EXPECT_FALSE(plan.matches(access, child, {}));
}

TEST(
    QueryPlanTest, OnlyChildOfWithoutParentDefinitionDoesNotMatch
)
{
    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = {},
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::OnlyChildOf,
        .parent = {}}};

    MockQueryAccess access;

    access.parentValue = ECS::Entity{.id = 2, .generation = 0};

    EXPECT_FALSE(plan.matches(access, ECS::Entity{.id = 1, .generation = 0}, {}));
}

TEST(
    QueryPlanTest, LayerFilterRequiresMatchingLayer
)
{
    const ECS::LayerID layer = 4;

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = {},
        .excluded = {},
        .optional = {},
        .layer = layer,
        .scene = {},
        .relationship = ECS::QueryRelationshipFilter::None,
        .parent = {}}};

    MockQueryAccess access;

    const ECS::Entity entity{.id = 1, .generation = 0};

    access.layerValue = layer;

    EXPECT_TRUE(plan.matches(access, entity, {}));

    access.layerValue = 5;

    EXPECT_FALSE(plan.matches(access, entity, {}));
}

TEST(
    QueryPlanTest, SceneFilterRequiresMatchingScene
)
{
    const ECS::SceneHandle scene{1, 2};

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = {},
        .excluded = {},
        .optional = {},
        .layer = {},
        .scene = scene,
        .relationship = ECS::QueryRelationshipFilter::None,
        .parent = {}}};

    MockQueryAccess access;

    const ECS::Entity entity{.id = 1, .generation = 0};

    access.sceneValue = scene;

    EXPECT_TRUE(plan.matches(access, entity, {}));

    access.sceneValue.reset();

    EXPECT_FALSE(plan.matches(access, entity, {}));

    access.sceneValue = ECS::SceneHandle{2, 2};

    EXPECT_FALSE(plan.matches(access, entity, {}));
}

TEST(
    QueryPlanTest, AllIndependentFiltersMustMatch
)
{
    const ECS::LayerID layer = 3;

    const ECS::SceneHandle scene{4, 5};

    const ECS::Entity parent{.id = 10, .generation = 0};

    ECS::ComponentMask required;

    required.set(ECS::TypeRegistry::id<Position>());

    ECS::QueryPlan const plan{ECS::QueryDefinition{
        .required = required,
        .excluded = {},
        .optional = {},
        .layer = layer,
        .scene = scene,
        .relationship = ECS::QueryRelationshipFilter::OnlyChildOf,
        .parent = parent}};

    MockQueryAccess access;

    const ECS::Entity entity{.id = 20, .generation = 0};

    access.layerValue = layer;
    access.sceneValue = scene;
    access.parentValue = parent;

    ECS::ComponentMask signature;

    signature.set(ECS::TypeRegistry::id<Position>());

    EXPECT_TRUE(plan.matches(access, entity, signature));

    access.layerValue = 99;

    EXPECT_FALSE(plan.matches(access, entity, signature));

    access.layerValue = layer;
    access.sceneValue.reset();

    EXPECT_FALSE(plan.matches(access, entity, signature));

    access.sceneValue = scene;
    access.parentValue.reset();

    EXPECT_FALSE(plan.matches(access, entity, signature));
}

} // namespace
