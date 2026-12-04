cmake_minimum_required(VERSION 3.22)

project(2DTransformLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

find_package(SFML 3 REQUIRED COMPONENTS Graphics)

add_executable(2d-transform-lab
    src/main.cpp
    src/Matrix3.cpp
    src/TransformState.cpp
)

target_include_directories(2d-transform-lab PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(2d-transform-lab PRIVATE
    SFML::Graphics
)

add_executable(matrix3-tests
    tests/Matrix3Tests.cpp
    src/Matrix3.cpp
    src/TransformState.cpp
)

target_include_directories(matrix3-tests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_test(NAME matrix3-tests COMMAND matrix3-tests)
