add_executable(
    ECSQueryTest
    ECS/QueryTest.cpp
)

target_link_libraries(
    ECSQueryTest
    PRIVATE
        ECSGameEngine
)

add_test(
    NAME ECSQueryTest
    COMMAND ECSQueryTest
)
