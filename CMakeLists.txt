
cmake_minimum_required(VERSION 3.22)

project(LaboratorioCG3D LANGUAGES C CXX)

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

add_executable(laboratorio-cg-3d
    src/main.cpp
    src/Geometry.cpp
    src/Matrix4.cpp
    src/Transform3D.cpp
    src/Camera.cpp
    src/Shader.cpp
    src/Mesh.cpp
    src/Renderer.cpp
)

target_include_directories(laboratorio-cg-3d PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_definitions(laboratorio-cg-3d PRIVATE
    CG3D_SHADER_DIR="${CMAKE_CURRENT_BINARY_DIR}/shaders"
)

target_link_libraries(laboratorio-cg-3d PRIVATE
    SFML::Window
    OpenGL::GL
    glad
)

# ============================================================
# 4. Testes do núcleo matemático
# ============================================================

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
