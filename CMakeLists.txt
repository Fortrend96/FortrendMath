cmake_minimum_required(VERSION 3.25)

project(
    FortrendMath
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(
    FortrendMath 
    STATIC 
    src/geometry.cpp
    src/basis.cpp
    src/affine.cpp
)

target_include_directories(FortrendMath PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(FortrendMathExample examples/main.cpp)

target_link_libraries(FortrendMathExample PRIVATE FortrendMath)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)

    add_executable(
        FortrendMathTests 
        tests/geometry_tests.cpp
        tests/vector_products_tests.cpp
        tests/basis_tests.cpp
        tests/affine_tests.cpp
    )

    target_link_libraries(FortrendMathTests PRIVATE FortrendMath GTest::gtest_main)

    include(GoogleTest)

    gtest_discover_tests(FortrendMathTests)
endif()
