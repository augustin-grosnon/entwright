#include "ECS/Core/Types.hpp"
#include "ECS/Core/TypeRegistry.hpp"
#include "ECS/Entity/Entity.hpp"
#include "ECS/Entity/EntitySignatures.hpp"
#include "ECS/Storage/Storage.hpp"
#include "ECS/Storage/StorageRegistry.hpp"

#include <gtest/gtest.h>

#include <vector>


namespace
{


struct Position
{
    float x;
    float y;

    auto operator==(
        const Position&
    ) const -> bool = default; // ? do we actually need to define operator==
};


struct Velocity
{
    float x;
    float y;

    auto operator==(
        const Velocity&
    ) const -> bool = default; // ? do we actually need to define operator==
};


auto makeEntity(
    ECS::EntityID id,
    ECS::Generation generation = 0
) -> ECS::Entity
{
    return
    {
        .id = id,
        .generation = generation
    };
}


TEST(
    StorageTest,
    StartsEmpty
)
{
    ECS::Storage<Position> storage;

    EXPECT_EQ(
        storage.size(),
        0
    );

    EXPECT_TRUE(
        storage.entities().empty()
    );
}


TEST(
    StorageTest,
    ReportsCorrectType
)
{
    ECS::Storage<Position> storage;

    EXPECT_EQ(
        storage.type(),
        ECS::TypeRegistry::id<Position>()
    );
}


TEST(
    StorageTest,
    AddStoresComponent
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(1);

    storage.add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );

    ASSERT_EQ(
        storage.size(),
        1
    );

    EXPECT_TRUE(
        storage.contains(entity)
    );

    EXPECT_EQ(
        storage.get(entity),
        (Position{
            .x = 10.0F,
            .y = 20.0F
        })
    );
}


TEST(
    StorageTest,
    AddStoresEntity
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(1);

    storage.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    ASSERT_EQ(
        storage.entities().size(),
        1
    );

    EXPECT_EQ(
        storage.entities()[0],
        entity
    );
}


TEST(
    StorageTest,
    AddingDuplicateEntityDoesNothing
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(1);

    storage.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    storage.add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );

    ASSERT_EQ(
        storage.size(),
        1
    );

    EXPECT_EQ(
        storage.get(entity),
        (Position{
            .x = 1.0F,
            .y = 2.0F
        })
    );
}


TEST(
    StorageTest,
    ContainsChecksEntityGeneration
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(
            1,
            3
        );

    const auto oldGeneration =
        makeEntity(
            1,
            2
        );

    storage.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    EXPECT_TRUE(
        storage.contains(entity)
    );

    EXPECT_FALSE(
        storage.contains(oldGeneration)
    );
}


TEST(
    StorageTest,
    ContainsReturnsFalseForUnknownEntity
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(100);

    EXPECT_FALSE(
        storage.contains(entity)
    );
}


TEST(
    StorageTest,
    ContainsReturnsFalseForOutOfRangeEntity
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(1000);

    EXPECT_FALSE(
        storage.contains(entity)
    );
}


TEST(
    StorageTest,
    RemoveDeletesComponent
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(1);

    storage.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    storage.remove(entity);

    EXPECT_FALSE(
        storage.contains(entity)
    );

    EXPECT_EQ(
        storage.size(),
        0
    );

    EXPECT_TRUE(
        storage.entities().empty()
    );
}


TEST(
    StorageTest,
    RemovingUnknownEntityDoesNothing
)
{
    ECS::Storage<Position> storage;

    const auto stored =
        makeEntity(1);

    const auto unknown =
        makeEntity(2);

    storage.add(
        stored,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    storage.remove(unknown);

    ASSERT_EQ(
        storage.size(),
        1
    );

    EXPECT_TRUE(
        storage.contains(stored)
    );
}


TEST(
    StorageTest,
    RemoveUsesSwapAndPop
)
{
    ECS::Storage<Position> storage;

    const auto first =
        makeEntity(1);

    const auto second =
        makeEntity(2);

    const auto third =
        makeEntity(3);

    storage.add(
        first,
        Position{
            .x = 1.0F,
            .y = 1.0F
        }
    );

    storage.add(
        second,
        Position{
            .x = 2.0F,
            .y = 2.0F
        }
    );

    storage.add(
        third,
        Position{
            .x = 3.0F,
            .y = 3.0F
        }
    );

    storage.remove(second);

    ASSERT_EQ(
        storage.size(),
        2
    );

    EXPECT_TRUE(
        storage.contains(first)
    );

    EXPECT_TRUE(
        storage.contains(third)
    );

    EXPECT_FALSE(
        storage.contains(second)
    );

    EXPECT_EQ(
        storage.get(third),
        (Position{
            .x = 3.0F,
            .y = 3.0F
        })
    );
}


TEST(
    StorageTest,
    RemoveLastEntityPreservesRemainingEntities
)
{
    ECS::Storage<Position> storage;

    const auto first =
        makeEntity(1);

    const auto second =
        makeEntity(2);

    storage.add(
        first,
        Position{
            .x = 1.0F,
            .y = 1.0F
        }
    );

    storage.add(
        second,
        Position{
            .x = 2.0F,
            .y = 2.0F
        }
    );

    storage.remove(second);

    ASSERT_EQ(
        storage.size(),
        1
    );

    EXPECT_TRUE(
        storage.contains(first)
    );

    EXPECT_FALSE(
        storage.contains(second)
    );

    EXPECT_EQ(
        storage.entities()[0],
        first
    );
}


TEST(
    StorageTest,
    SparseStorageHandlesLargeEntityIDs
)
{
    ECS::Storage<Position> storage;

    const auto first =
        makeEntity(1);

    const auto distant =
        makeEntity(1000);

    storage.add(
        first,
        Position{
            .x = 1.0F,
            .y = 1.0F
        }
    );

    storage.add(
        distant,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );

    EXPECT_TRUE(
        storage.contains(first)
    );

    EXPECT_TRUE(
        storage.contains(distant)
    );

    EXPECT_EQ(
        storage.get(distant),
        (Position{
            .x = 10.0F,
            .y = 20.0F
        })
    );
}


TEST(
    StorageTest,
    GetRawReturnsStoredComponent
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(1);

    storage.add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );

    auto* raw =
        storage.getRaw(entity);

    ASSERT_NE(
        raw,
        nullptr
    );

    auto* position =
        static_cast<Position*>(raw);

    EXPECT_EQ(
        *position,
        (Position{
            .x = 10.0F,
            .y = 20.0F
        })
    );
}


TEST(
    StorageTest,
    ConstGetRawReturnsStoredComponent
)
{
    ECS::Storage<Position> storage;

    const auto entity =
        makeEntity(1);

    storage.add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );

    const auto& constStorage =
        storage;

    const auto* raw =
        constStorage.getRaw(entity);

    ASSERT_NE(
        raw,
        nullptr
    );

    const auto* position =
        static_cast<const Position*>(raw);

    EXPECT_EQ(
        *position,
        (Position{
            .x = 10.0F,
            .y = 20.0F
        })
    );
}


TEST(
    StorageRegistryTest,
    StartsWithoutStorages
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    EXPECT_TRUE(
        registry.storages().empty()
    );
}


TEST(
    StorageRegistryTest,
    AddLazilyCreatesStorage
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    registry.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    EXPECT_EQ(
        registry.storages().size(),
        1
    );

    EXPECT_TRUE(
        registry.has<Position>(entity)
    );
}


TEST(
    StorageRegistryTest,
    AddUpdatesEntitySignature
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    registry.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    EXPECT_TRUE(
        signatures.has(
            entity,
            ECS::TypeRegistry::id<Position>()
        )
    );
}


TEST(
    StorageRegistryTest,
    MultipleComponentTypesHaveSeparateStorages
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    registry.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    registry.add(
        entity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );

    EXPECT_EQ(
        registry.storages().size(),
        2
    );

    EXPECT_TRUE(
        registry.has<Position>(entity)
    );

    EXPECT_TRUE(
        registry.has<Velocity>(entity)
    );

    EXPECT_EQ(
        registry.get<Position>(entity),
        (Position{
            .x = 1.0F,
            .y = 2.0F
        })
    );

    EXPECT_EQ(
        registry.get<Velocity>(entity),
        (Velocity{
            .x = 3.0F,
            .y = 4.0F
        })
    );
}


TEST(
    StorageRegistryTest,
    RemoveRemovesComponentAndSignature
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    registry.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    registry.remove<Position>(
        entity
    );

    EXPECT_FALSE(
        registry.has<Position>(entity)
    );

    EXPECT_FALSE(
        signatures.has(
            entity,
            ECS::TypeRegistry::id<Position>()
        )
    );
}


TEST(
    StorageRegistryTest,
    RemovingUnknownComponentDoesNothing
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    registry.remove<Position>(
        entity
    );

    EXPECT_TRUE(
        registry.storages().empty()
    );

    EXPECT_FALSE(
        signatures.has(
            entity,
            ECS::TypeRegistry::id<Position>()
        )
    );
}


TEST(
    StorageRegistryTest,
    RemoveEntityRemovesEntityFromAllStorages
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    registry.add(
        entity,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    registry.add(
        entity,
        Velocity{
            .x = 3.0F,
            .y = 4.0F
        }
    );

    registry.removeEntity(
        entity
    );

    EXPECT_FALSE(
        registry.has<Position>(entity)
    );

    EXPECT_FALSE(
        registry.has<Velocity>(entity)
    );
}


TEST(
    StorageRegistryTest,
    RemoveEntityKeepsStoragesAvailable
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto first =
        makeEntity(1);

    const auto second =
        makeEntity(2);

    registry.add(
        first,
        Position{
            .x = 1.0F,
            .y = 2.0F
        }
    );

    registry.add(
        second,
        Position{
            .x = 3.0F,
            .y = 4.0F
        }
    );

    registry.removeEntity(
        first
    );

    EXPECT_EQ(
        registry.storages().size(),
        1
    );

    EXPECT_FALSE(
        registry.has<Position>(first)
    );

    EXPECT_TRUE(
        registry.has<Position>(second)
    );

    EXPECT_EQ(
        registry.get<Position>(second),
        (Position{
            .x = 3.0F,
            .y = 4.0F
        })
    );
}


TEST(
    StorageRegistryTest,
    GetRawReturnsComponentForKnownType
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    registry.add(
        entity,
        Position{
            .x = 10.0F,
            .y = 20.0F
        }
    );

    auto* raw =
        registry.getRaw(
            ECS::TypeRegistry::id<Position>(),
            entity
        );

    ASSERT_NE(
        raw,
        nullptr
    );

    const auto* position =
        static_cast<const Position*>(raw);

    EXPECT_EQ(
        *position,
        (Position{
            .x = 10.0F,
            .y = 20.0F
        })
    );
}


TEST(
    StorageRegistryTest,
    GetRawReturnsNullForUnknownType
)
{
    ECS::EntitySignatures signatures;

    ECS::StorageRegistry registry(
        signatures
    );

    const auto entity =
        makeEntity(1);

    EXPECT_EQ(
        registry.getRaw(
            ECS::TypeRegistry::id<Position>(),
            entity
        ),
        nullptr
    );
}


}
