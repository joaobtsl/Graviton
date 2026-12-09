cmake_minimum_required(VERSION 3.20)

project(graviton LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(graviton_core STATIC
    src/vector2.cpp
    src/physics.cpp
    src/integrator.cpp
    src/simulation.cpp
)

target_include_directories(graviton_core PUBLIC
    include
)

add_executable(graviton
    src/main.cpp
)

target_link_libraries(graviton PRIVATE graviton_core)

function(graviton_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /utf-8
        )
    else()
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
        )
    endif()
endfunction()

graviton_enable_warnings(graviton)
graviton_enable_warnings(graviton_core)

include(CTest)

if(BUILD_TESTING)
    add_executable(graviton_tests
        tests/simulation_tests.cpp
    )

    target_link_libraries(graviton_tests PRIVATE graviton_core)
    graviton_enable_warnings(graviton_tests)

    add_test(NAME graviton_tests COMMAND graviton_tests)
endif()
