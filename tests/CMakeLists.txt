include(FetchContent)

find_package(
    GTest
    CONFIG QUIET
)

if (NOT GTest_FOUND)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    )

    if (MSVC)
        set(
            gtest_force_shared_crt
            ON
            CACHE BOOL
            ""
            FORCE
        )
    endif()

    FetchContent_MakeAvailable(
        googletest
    )
endif()

include(GoogleTest)

function(
    ecs_add_test
    TEST_NAME
    TEST_SOURCE
)
    add_executable(
        ${TEST_NAME}
        ${TEST_SOURCE}
    )

    target_link_libraries(
        ${TEST_NAME}
        PRIVATE
            ECSGameEngine
            GTest::gtest_main
    )

    target_compile_features(
        ${TEST_NAME}
        PRIVATE
            cxx_std_23
    )

    if (MSVC)
        target_compile_options(
            ${TEST_NAME}
            PRIVATE
                /W4
        )
    else()
        target_compile_options(
            ${TEST_NAME}
            PRIVATE
                -Wall
                -Wextra
                -Wpedantic
        )
    endif()

    gtest_discover_tests(
        ${TEST_NAME}
    )
endfunction()


ecs_add_test(
    ECSEntityTest
    ECS/Entity/EntityTest.cpp
)

ecs_add_test(
    ECSEntityAccessTest
    ECS/Entity/EntityAccessTest.cpp
)

ecs_add_test(
    ECSEntityRefTest
    ECS/Entity/EntityRefTest.cpp
)

ecs_add_test(
    ECSComponentTest
    ECS/Component/ComponentTest.cpp
)

ecs_add_test(
    ECSStorageTest
    ECS/Storage/StorageTest.cpp
)

ecs_add_test(
    ECSComponentMaskTest
    ECS/Core/ComponentMaskTest.cpp
)

ecs_add_test(
    ECSQueryTest
    ECS/Query/QueryTest.cpp
)

ecs_add_test(
    ECSQueryCacheTest
    ECS/Query/QueryCacheTest.cpp
)

ecs_add_test(
    ECSQueryPlanTest
    ECS/Query/QueryPlanTest.cpp
)

ecs_add_test(
    ECSCommandTest
    ECS/Command/CommandTest.cpp
)

ecs_add_test(
    ECSCommandLayerTest
    ECS/Command/CommandLayerTest.cpp
)

ecs_add_test(
    ECSCommandRelationshipTest
    ECS/Command/CommandRelationshipTest.cpp
)

ecs_add_test(
    ECSCommandSceneTest
    ECS/Command/CommandSceneTest.cpp
)

ecs_add_test(
    ECSCommandWorldTest
    ECS/Command/CommandWorldTest.cpp
)

ecs_add_test(
    ECSSchedulerTest
    ECS/System/SchedulerTest.cpp
)

ecs_add_test(
    ECSWorldLifeCycleTest
    ECS/System/WorldLifeCycleTest.cpp
)

ecs_add_test(
    ECSResourceTest
    ECS/Resource/ResourceTest.cpp
)

ecs_add_test(
    ECSEventTest
    ECS/Event/EventTest.cpp
)

ecs_add_test(
    ECSAssetTest
    ECS/Asset/AssetTest.cpp
)

ecs_add_test(
    ECSAssetLoaderTest
    ECS/Asset/AssetLoaderTest.cpp
)

ecs_add_test(
    ECSRelationshipManagerTest
    ECS/Relationship/RelationshipManagerTest.cpp
)

ecs_add_test(
    ECSWorldRelationshipTest
    ECS/Relationship/WorldRelationshipTest.cpp
)

ecs_add_test(
    ECSSceneManagerTest
    ECS/Scene/SceneManagerTest.cpp
)

ecs_add_test(
    ECSWorldSceneTest
    ECS/Scene/WorldSceneTest.cpp
)

ecs_add_test(
    ECSLayerManagerTest
    ECS/Layer/LayerManagerTest.cpp
)
