#include "ECS/Core/ComponentMask.hpp"
#include "ECS/Core/TypeID.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Query/QueryAccess.hpp"
#include "ECS/Query/QueryDefinition.hpp"
#include "ECS/Query/QueryPlan.hpp"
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


class MockQueryAccess final :
    public ECS::QueryAccess
{
public:

    [[nodiscard]]
    auto signature(
        ECS::Entity /*entity*/
    ) const -> const ECS::ComponentMask& override
    {
        return signature_;
    }


    auto getComponent(
        ECS::Entity /*entity*/,
        ECS::TypeID /*type*/
    ) -> void* override
    {
        return nullptr;
    }


    [[nodiscard]]
    auto scene(
        ECS::Entity /*entity*/
    ) const
        -> std::optional<ECS::SceneHandle> override
    {
        return scene_;
    }


    [[nodiscard]]
    auto layer(
        ECS::Entity /*entity*/
    ) const -> ECS::LayerID override
    {
        return layer_;
    }


    [[nodiscard]]
    auto parent(
        ECS::Entity /*entity*/
    ) const
        -> std::optional<ECS::Entity> override
    {
        return parent_;
    }


    [[nodiscard]]
    auto hasChildren(
        ECS::Entity /*entity*/
    ) const -> bool override
    {
        return hasChildren_;
    }


    ECS::ComponentMask signature_;

    std::optional<ECS::SceneHandle> scene_;

    ECS::LayerID layer_{};

    std::optional<ECS::Entity> parent_;

    bool hasChildren_ = false;
};


TEST(
    QueryPlanTest,
    RequiredComponentsMustBePresent
)
{
    ECS::ComponentMask required;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::None,
            .parent = {}
        }
    };

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_TRUE(
        plan.matches(signature)
    );
}


TEST(
    QueryPlanTest,
    MissingRequiredComponentDoesNotMatch
)
{
    ECS::ComponentMask required;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::None,
            .parent = {}
        }
    };

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_FALSE(
        plan.matches(signature)
    );
}


TEST(
    QueryPlanTest,
    ExcludedComponentPreventsMatch
)
{
    ECS::ComponentMask required;
    ECS::ComponentMask excluded;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    excluded.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = excluded,
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::None,
            .parent = {}
        }
    };

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Position>()
    );

    signature.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_FALSE(
        plan.matches(signature)
    );
}


TEST(
    QueryPlanTest,
    AdditionalComponentsAreAllowed
)
{
    ECS::ComponentMask required;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::None,
            .parent = {}
        }
    };

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Position>()
    );

    signature.set(
        ECS::TypeRegistry::id<Velocity>()
    );

    EXPECT_TRUE(
        plan.matches(signature)
    );
}


TEST(
    QueryPlanTest,
    OptionalComponentsDoNotAffectSignatureMatching
)
{
    ECS::ComponentMask required;
    ECS::ComponentMask optional;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    optional.set(
        ECS::TypeRegistry::id<Health>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .optional = optional,
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::None,
            .parent = {}
        }
    };

    ECS::ComponentMask withoutOptional;

    withoutOptional.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::ComponentMask withOptional;

    withOptional.set(
        ECS::TypeRegistry::id<Position>()
    );

    withOptional.set(
        ECS::TypeRegistry::id<Health>()
    );

    EXPECT_TRUE(
        plan.matches(withoutOptional)
    );

    EXPECT_TRUE(
        plan.matches(withOptional)
    );
}


TEST(
    QueryPlanTest,
    WithParentRequiresParent
)
{
    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = {},
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::WithParent,
            .parent = {}
        }
    };

    MockQueryAccess access;

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    access.parent_ =
        ECS::Entity{
            .id = 2,
            .generation = 0
        };

    EXPECT_TRUE(
        plan.matches(
            access,
            entity,
            {}
        )
    );

    access.parent_.reset();

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            {}
        )
    );
}


TEST(
    QueryPlanTest,
    WithoutParentRequiresNoParent
)
{
    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = {},
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::WithoutParent,
            .parent = {}
        }
    };

    MockQueryAccess access;

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    EXPECT_TRUE(
        plan.matches(
            access,
            entity,
            {}
        )
    );

    access.parent_ =
        ECS::Entity{
            .id = 2,
            .generation = 0
        };

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            {}
        )
    );
}


TEST(
    QueryPlanTest,
    WithChildrenRequiresAtLeastOneChild
)
{
    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = {},
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::WithChildren,
            .parent = {}
        }
    };

    MockQueryAccess access;

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            {}
        )
    );

    access.hasChildren_ = true;

    EXPECT_TRUE(
        plan.matches(
            access,
            entity,
            {}
        )
    );
}


TEST(
    QueryPlanTest,
    OnlyChildOfRequiresMatchingParent
)
{
    const ECS::Entity parent{
        .id = 10,
        .generation = 0
    };

    const ECS::Entity otherParent{
        .id = 20,
        .generation = 0
    };

    const ECS::Entity child{
        .id = 30,
        .generation = 0
    };

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = {},
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::OnlyChildOf,
            .parent = parent
        }
    };

    MockQueryAccess access;

    access.parent_ = parent;

    EXPECT_TRUE(
        plan.matches(
            access,
            child,
            {}
        )
    );

    access.parent_ = otherParent;

    EXPECT_FALSE(
        plan.matches(
            access,
            child,
            {}
        )
    );

    access.parent_.reset();

    EXPECT_FALSE(
        plan.matches(
            access,
            child,
            {}
        )
    );
}


TEST(
    QueryPlanTest,
    OnlyChildOfWithoutParentDefinitionDoesNotMatch
)
{
    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = {},
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::OnlyChildOf,
            .parent = {}
        }
    };

    MockQueryAccess access;

    access.parent_ =
        ECS::Entity{
            .id = 2,
            .generation = 0
        };

    EXPECT_FALSE(
        plan.matches(
            access,
            ECS::Entity{
                .id = 1,
                .generation = 0
            },
            {}
        )
    );
}


TEST(
    QueryPlanTest,
    LayerFilterRequiresMatchingLayer
)
{
    const ECS::LayerID layer = 4;

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = {},
            .excluded = {},
            .optional = {},
            .layer = layer,
            .scene = {},
            .relationship =
                ECS::QueryRelationshipFilter::None,
            .parent = {}
        }
    };

    MockQueryAccess access;

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    access.layer_ = layer;

    EXPECT_TRUE(
        plan.matches(
            access,
            entity,
            {}
        )
    );

    access.layer_ = 5;

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            {}
        )
    );
}


TEST(
    QueryPlanTest,
    SceneFilterRequiresMatchingScene
)
{
    const ECS::SceneHandle scene{
        1,
        2
    };

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = {},
            .excluded = {},
            .optional = {},
            .layer = {},
            .scene = scene,
            .relationship =
                ECS::QueryRelationshipFilter::None,
            .parent = {}
        }
    };

    MockQueryAccess access;

    const ECS::Entity entity{
        .id = 1,
        .generation = 0
    };

    access.scene_ = scene;

    EXPECT_TRUE(
        plan.matches(
            access,
            entity,
            {}
        )
    );

    access.scene_.reset();

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            {}
        )
    );

    access.scene_ =
        ECS::SceneHandle{
            2,
            2
        };

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            {}
        )
    );
}


TEST(
    QueryPlanTest,
    AllIndependentFiltersMustMatch
)
{
    const ECS::LayerID layer = 3;

    const ECS::SceneHandle scene{
        4,
        5
    };

    const ECS::Entity parent{
        .id = 10,
        .generation = 0
    };

    ECS::ComponentMask required;

    required.set(
        ECS::TypeRegistry::id<Position>()
    );

    ECS::QueryPlan plan{
        ECS::QueryDefinition{
            .required = required,
            .excluded = {},
            .optional = {},
            .layer = layer,
            .scene = scene,
            .relationship =
                ECS::QueryRelationshipFilter::OnlyChildOf,
            .parent = parent
        }
    };

    MockQueryAccess access;

    const ECS::Entity entity{
        .id = 20,
        .generation = 0
    };

    access.layer_ = layer;
    access.scene_ = scene;
    access.parent_ = parent;

    ECS::ComponentMask signature;

    signature.set(
        ECS::TypeRegistry::id<Position>()
    );

    EXPECT_TRUE(
        plan.matches(
            access,
            entity,
            signature
        )
    );

    access.layer_ = 99;

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            signature
        )
    );

    access.layer_ = layer;
    access.scene_.reset();

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            signature
        )
    );

    access.scene_ = scene;
    access.parent_.reset();

    EXPECT_FALSE(
        plan.matches(
            access,
            entity,
            signature
        )
    );
}


}
