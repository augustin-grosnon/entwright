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


add_executable(
    ECSCommandTest
    ECS/CommandTest.cpp
)

target_link_libraries(
    ECSCommandTest
    PRIVATE
        ECSGameEngine
)

add_test(
    NAME ECSCommandTest
    COMMAND ECSCommandTest
)
