
cmake_minimum_required(VERSION 3.22)

project(2DTransformLab LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# ============================================================
# 1. Dependências externas
# ============================================================

find_package(SFML 3 REQUIRED COMPONENTS Window)
find_package(OpenGL REQUIRED)

include(FetchContent)

# ============================================================
# 2. GLAD 2 - OpenGL Function Loader
# ============================================================

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad
    GIT_TAG v2.0.6
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glad)

add_subdirectory(
    "${glad_SOURCE_DIR}/cmake"
    "${glad_BINARY_DIR}/cmake"
)

glad_add_library(glad
    REPRODUCIBLE
    EXCLUDE_FROM_ALL
    LOADER
    API gl:core=3.3
)

# ============================================================
# 3. Aplicação - SFML Window e OpenGL Core
# ============================================================

configure_file(
    "${PROJECT_SOURCE_DIR}/shaders/mesh.vert"
    "${CMAKE_CURRENT_BINARY_DIR}/shaders/mesh.vert"
    COPYONLY
)
configure_file(
    "${PROJECT_SOURCE_DIR}/shaders/mesh.frag"
    "${CMAKE_CURRENT_BINARY_DIR}/shaders/mesh.frag"
    COPYONLY
)

add_executable(2d-transform-lab
    src/main.cpp
    src/Matrix3.cpp
    src/TransformState.cpp
    src/Geometry.cpp
    src/Matrix4.cpp
    src/Transform3D.cpp
    src/Camera.cpp
    src/Shader.cpp
    src/Mesh.cpp
    src/Renderer.cpp
)

target_include_directories(2d-transform-lab PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_definitions(2d-transform-lab PRIVATE
    TRANSFORM_LAB_SHADER_DIR="${CMAKE_CURRENT_BINARY_DIR}/shaders"
)

target_link_libraries(2d-transform-lab PRIVATE
    SFML::Window
    OpenGL::GL
    glad
)

# ============================================================
# 6. Testes do núcleo matemático
# ============================================================

add_executable(matrix3-tests
    tests/Matrix3Tests.cpp
    src/Matrix3.cpp
    src/TransformState.cpp
)

target_include_directories(matrix3-tests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_test(
    NAME matrix3-tests
    COMMAND matrix3-tests
)

add_executable(matrix4-tests
    tests/Matrix4Tests.cpp
    src/Matrix4.cpp
    src/Transform3D.cpp
    src/Camera.cpp
)

target_include_directories(matrix4-tests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_test(
    NAME matrix4-tests
    COMMAND matrix4-tests
)

add_executable(geometry-tests
    tests/GeometryTests.cpp
    src/Geometry.cpp
)

target_include_directories(geometry-tests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

add_test(
    NAME geometry-tests
    COMMAND geometry-tests
)
