include(
    FetchContent
)

set(
    RAYLIB_VERSION
    6.0
)

find_package(
    raylib
    ${RAYLIB_VERSION}
    QUIET
)

if (NOT raylib_FOUND)
    FetchContent_Declare(
        raylib
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
        SYSTEM
    )

    FetchContent_MakeAvailable(
        raylib
    )
endif()

add_executable(
    ArenaSurvival
)

target_sources(
    ArenaSurvival
    PRIVATE
        src/Drawing.cpp
        src/Game.cpp
        src/HudSystem.cpp
        src/Prefabs.cpp
        src/RenderSystem.cpp
        src/main.cpp
)

target_include_directories(
    ArenaSurvival
    PRIVATE
        include
)

target_compile_features(
    ArenaSurvival
    PRIVATE
        cxx_std_23
)

target_link_libraries(
    ArenaSurvival
    PRIVATE
        ECSGameEngine
        raylib
)

if (MSVC)
    target_compile_options(
        ArenaSurvival
        PRIVATE
            /W4
    )
else()
    target_compile_options(
        ArenaSurvival
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()
