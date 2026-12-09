#include "Renderer.hpp"

#include <glad/gl.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr int GLYPH_COLUMNS = 5;
constexpr int GLYPH_ROWS = 7;
constexpr float GLYPH_ADVANCE = 6.0f;
constexpr float LINE_ADVANCE = 9.0f;

std::vector<Mesh> makePrimitiveMeshes() {
    constexpr std::array<PrimitiveType, 5> types{{
        PrimitiveType::Cube,
        PrimitiveType::Sphere,
        PrimitiveType::Cylinder,
        PrimitiveType::Cone,
        PrimitiveType::Plane
    }};
    std::vector<Mesh> meshes;
    meshes.reserve(types.size());
    for (const PrimitiveType type : types) {
        const GeometryData geometry = generateGeometry(type);
        meshes.emplace_back(geometry.vertices, geometry.indices, GL_TRIANGLES);
    }
    return meshes;
}

std::pair<std::vector<MeshVertex>, std::vector<std::uint32_t>>
gridAndAxesGeometry() {
    std::vector<MeshVertex> vertices;
    std::vector<std::uint32_t> indices;

    const auto addLine = [&vertices, &indices](const std::array<float, 3>& from,
                                               const std::array<float, 3>& to,
                                               const std::array<float, 3>& color) {
        const std::uint32_t first = static_cast<std::uint32_t>(vertices.size());
        vertices.push_back({from[0], from[1], from[2],
                            color[0], color[1], color[2]});
        vertices.push_back({to[0], to[1], to[2],
                            color[0], color[1], color[2]});
        indices.push_back(first);
        indices.push_back(first + 1);
    };

    constexpr float extent = 10.0f;
    constexpr float gridY = -1.015f;
    constexpr std::array<float, 3> gridColor{{0.25f, 0.28f, 0.33f}};
    for (int coordinate = -10; coordinate <= 10; ++coordinate) {
        const float value = static_cast<float>(coordinate);
        addLine({-extent, gridY, value}, {extent, gridY, value}, gridColor);
        addLine({value, gridY, -extent}, {value, gridY, extent}, gridColor);
    }

    addLine({-12.0f, gridY, 0.0f}, {12.0f, gridY, 0.0f},
            {{0.95f, 0.25f, 0.22f}});
    addLine({0.0f, -1.0f, 0.0f}, {0.0f, 5.0f, 0.0f},
            {{0.25f, 0.92f, 0.38f}});
    addLine({0.0f, gridY, -12.0f}, {0.0f, gridY, 12.0f},
            {{0.25f, 0.55f, 1.0f}});

    return {std::move(vertices), std::move(indices)};
}

Transform3D makeInitialTransform() {
    Transform3D transform;
    transform.rotation = {18.0 * PI / 180.0, 28.0 * PI / 180.0, 0.0};
    return transform;
}

void addQuad(std::vector<MeshVertex>& vertices,
             std::vector<std::uint32_t>& indices,
             float left,
             float top,
             float right,
             float bottom,
             const std::array<float, 3>& color) {
    const std::uint32_t first = static_cast<std::uint32_t>(vertices.size());
    vertices.push_back({left, top, 0.0f, color[0], color[1], color[2], 0.0f, 0.0f, 1.0f});
    vertices.push_back({right, top, 0.0f, color[0], color[1], color[2], 0.0f, 0.0f, 1.0f});
    vertices.push_back({right, bottom, 0.0f, color[0], color[1], color[2], 0.0f, 0.0f, 1.0f});
    vertices.push_back({left, bottom, 0.0f, color[0], color[1], color[2], 0.0f, 0.0f, 1.0f});
    indices.insert(indices.end(),
                   {first, first + 1, first + 2,
                    first + 2, first + 3, first});
}

std::array<std::uint8_t, 7> glyph(char character) {
    switch (character) {
    case 'A': return {14, 17, 17, 31, 17, 17, 17};
    case 'B': return {30, 17, 17, 30, 17, 17, 30};
    case 'C': return {14, 17, 16, 16, 16, 17, 14};
    case 'D': return {30, 17, 17, 17, 17, 17, 30};
    case 'E': return {31, 16, 16, 30, 16, 16, 31};
    case 'F': return {31, 16, 16, 30, 16, 16, 16};
    case 'G': return {14, 17, 16, 23, 17, 17, 15};
    case 'H': return {17, 17, 17, 31, 17, 17, 17};
    case 'I': return {14, 4, 4, 4, 4, 4, 14};
    case 'J': return {7, 2, 2, 2, 18, 18, 12};
    case 'K': return {17, 18, 20, 24, 20, 18, 17};
    case 'L': return {16, 16, 16, 16, 16, 16, 31};
    case 'M': return {17, 27, 21, 21, 17, 17, 17};
    case 'N': return {17, 25, 21, 19, 17, 17, 17};
    case 'O': return {14, 17, 17, 17, 17, 17, 14};
    case 'P': return {30, 17, 17, 30, 16, 16, 16};
    case 'Q': return {14, 17, 17, 17, 21, 18, 13};
    case 'R': return {30, 17, 17, 30, 20, 18, 17};
    case 'S': return {15, 16, 16, 14, 1, 1, 30};
    case 'T': return {31, 4, 4, 4, 4, 4, 4};
    case 'U': return {17, 17, 17, 17, 17, 17, 14};
    case 'V': return {17, 17, 17, 17, 17, 10, 4};
    case 'W': return {17, 17, 17, 21, 21, 21, 10};
    case 'X': return {17, 17, 10, 4, 10, 17, 17};
    case 'Y': return {17, 17, 10, 4, 4, 4, 4};
    case 'Z': return {31, 1, 2, 4, 8, 16, 31};
    case '0': return {14, 17, 19, 21, 25, 17, 14};
    case '1': return {4, 12, 4, 4, 4, 4, 14};
    case '2': return {14, 17, 1, 2, 4, 8, 31};
    case '3': return {30, 1, 1, 14, 1, 1, 30};
    case '4': return {2, 6, 10, 18, 31, 2, 2};
    case '5': return {31, 16, 16, 30, 1, 1, 30};
    case '6': return {14, 16, 16, 30, 17, 17, 14};
    case '7': return {31, 1, 2, 4, 8, 8, 8};
    case '8': return {14, 17, 17, 14, 17, 17, 14};
    case '9': return {14, 17, 17, 15, 1, 1, 14};
    case ':': return {0, 12, 12, 0, 12, 12, 0};
    case '.': return {0, 0, 0, 0, 0, 12, 12};
    case '-': return {0, 0, 0, 31, 0, 0, 0};
    case '+': return {0, 4, 4, 31, 4, 4, 0};
    case '/': return {1, 2, 2, 4, 8, 8, 16};
    case ' ': return {0, 0, 0, 0, 0, 0, 0};
    default: return {31, 17, 5, 4, 4, 0, 4};
    }
}

std::string formatValue(double value, int precision, bool showSign) {
    std::ostringstream stream;
    if (showSign) {
        stream << std::showpos;
    }
    stream << std::fixed << std::setprecision(precision) << value;
    return stream.str();
}

const char* modeName(TransformEditMode mode) {
    switch (mode) {
    case TransformEditMode::Translation: return "TRANSLATE";
    case TransformEditMode::Rotation: return "ROTATE";
    case TransformEditMode::Scale: return "SCALE";
    }
    return "TRANSLATE";
}

char axisName(TransformAxis axis) {
    switch (axis) {
    case TransformAxis::X: return 'X';
    case TransformAxis::Y: return 'Y';
    case TransformAxis::Z: return 'Z';
    }
    return 'X';
}

std::vector<std::string> hudLines(const Transform3D& transform,
                                 const Camera& camera,
                                 TransformEditMode mode,
                                 TransformAxis axis,
                                 PrimitiveType primitive,
                                 bool lightingEnabled,
                                 float ambientIntensity,
                                 float diffuseIntensity,
                                 float specularIntensity,
                                 float shininess,
                                 double lightAzimuth,
                                 double lightElevation) {
    const double radiansToDegrees = 180.0 / PI;
    const Vector3 rotationDegrees = transform.rotation * radiansToDegrees;
    const char* projection =
        camera.projectionMode() == ProjectionMode::Perspective
            ? "PERSPECTIVE"
            : "ORTHOGRAPHIC";

    return {
        "3D TRANSFORM LAB",
        std::string("OBJECT: ") + primitiveName(primitive),
        "POS X:" + formatValue(transform.position.x, 2, true) +
            " Y:" + formatValue(transform.position.y, 2, true) +
            " Z:" + formatValue(transform.position.z, 2, true),
        "ROT X:" + formatValue(rotationDegrees.x, 1, true) +
            " Y:" + formatValue(rotationDegrees.y, 1, true) +
            " Z:" + formatValue(rotationDegrees.z, 1, true),
        "SCALE X:" + formatValue(transform.scale.x, 2, false) +
            " Y:" + formatValue(transform.scale.y, 2, false) +
            " Z:" + formatValue(transform.scale.z, 2, false),
        std::string("PROJECTION: ") + projection,
        std::string("EDIT: ") + modeName(mode) + " AXIS: " + axisName(axis),
        std::string("LIGHTING: ") + (lightingEnabled ? "ON" : "OFF") +
            " AMB:" + formatValue(ambientIntensity, 2, false) +
            " DIF:" + formatValue(diffuseIntensity, 2, false) +
            " SPEC:" + formatValue(specularIntensity, 2, false),
        "SHININESS:" + formatValue(shininess, 1, false) +
            " LIGHT AZ:" + formatValue(lightAzimuth * 180.0 / PI, 0, true) +
            " EL:" + formatValue(lightElevation * 180.0 / PI, 0, true),
        "LIGHT L ON/OFF  Q/E AMB  R/F DIF",
        "T/G SPEC  B/N SHINE  A/D AZ  W/S EL",
        "1/2/3 MODE  X/Y/Z AXIS",
        "ARROWS EDIT  U UNDO",
        "DRAG ORBIT  WHEEL ZOOM",
        "0 RESET ALL  P PROJECTION"
    };
}

void appendText(std::vector<MeshVertex>& vertices,
                std::vector<std::uint32_t>& indices,
                const std::vector<std::string>& lines,
                float originX,
                float originY,
                float pixelSize) {
    constexpr std::array<float, 3> color{{0.88f, 0.92f, 1.0f}};
    for (std::size_t lineIndex = 0; lineIndex < lines.size(); ++lineIndex) {
        float cursorX = originX;
        const float cursorY =
            originY + static_cast<float>(lineIndex) * LINE_ADVANCE * pixelSize;
        for (const char character : lines[lineIndex]) {
            const auto bitmap = glyph(character);
            for (int row = 0; row < GLYPH_ROWS; ++row) {
                for (int column = 0; column < GLYPH_COLUMNS; ++column) {
                    if ((bitmap[static_cast<std::size_t>(row)] &
                         (1 << (4 - column))) != 0) {
                        const float left =
                            cursorX + static_cast<float>(column) * pixelSize;
                        const float top =
                            cursorY + static_cast<float>(row) * pixelSize;
                        addQuad(vertices, indices,
                                left, top, left + pixelSize, top + pixelSize,
                                color);
                    }
                }
            }
            cursorX += GLYPH_ADVANCE * pixelSize;
        }
    }
}

void convertScreenToClipSpace(std::vector<MeshVertex>& vertices,
                              float viewportWidth,
                              float viewportHeight) {
    const float xScale = 2.0f / viewportWidth;
    const float yScale = 2.0f / viewportHeight;
    for (MeshVertex& vertex : vertices) {
        vertex.x = vertex.x * xScale - 1.0f;
        vertex.y = 1.0f - vertex.y * yScale;
    }
}

} // namespace

Renderer::Renderer(unsigned int width,
                   unsigned int height,
                   const std::string& vertexShaderPath,
                   const std::string& fragmentShaderPath)
    : shader_(vertexShaderPath, fragmentShaderPath),
      primitiveMeshes_(makePrimitiveMeshes()),
      gridAndAxes_([&] {
          auto geometry = gridAndAxesGeometry();
          return Mesh(geometry.first, geometry.second, GL_LINES);
      }()),
      hudBackground_(GL_TRIANGLES),
      hudText_(GL_TRIANGLES),
      initialTransform_(makeInitialTransform()),
      cubeTransform_(initialTransform_),
      camera_(),
      undoHistory_(),
      editMode_(TransformEditMode::Translation),
      activeAxis_(TransformAxis::X),
      selectedPrimitive_(PrimitiveType::Cube),
      lightingEnabled_(true),
      ambientIntensity_(0.18f),
      diffuseIntensity_(0.75f),
      specularIntensity_(0.65f),
      shininess_(32.0f),
      lightAzimuth_(0.7853981633974483),
      lightElevation_(0.7853981633974483),
      width_(width),
      height_(height) {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    glClearColor(0.055f, 0.065f, 0.085f, 1.0f);
    resize(width, height);
}

void Renderer::resize(unsigned int width, unsigned int height) {
    width_ = width;
    height_ = height;
    glViewport(0, 0, static_cast<GLsizei>(width_), static_cast<GLsizei>(height_));
}

void Renderer::setEditMode(TransformEditMode mode) {
    editMode_ = mode;
}

void Renderer::setActiveAxis(TransformAxis axis) {
    activeAxis_ = axis;
}

void Renderer::nextPrimitive() {
    switch (selectedPrimitive_) {
    case PrimitiveType::Cube:
        selectedPrimitive_ = PrimitiveType::Sphere;
        break;
    case PrimitiveType::Sphere:
        selectedPrimitive_ = PrimitiveType::Cylinder;
        break;
    case PrimitiveType::Cylinder:
        selectedPrimitive_ = PrimitiveType::Cone;
        break;
    case PrimitiveType::Cone:
        selectedPrimitive_ = PrimitiveType::Plane;
        break;
    case PrimitiveType::Plane:
        selectedPrimitive_ = PrimitiveType::Cube;
        break;
    }
}

void Renderer::adjustTransform(int direction) {
    if (direction == 0) {
        return;
    }
    direction = direction < 0 ? -1 : 1;
    undoHistory_.push_back(cubeTransform_);

    double* component = nullptr;
    switch (activeAxis_) {
    case TransformAxis::X:
        component = editMode_ == TransformEditMode::Translation
                        ? &cubeTransform_.position.x
                        : editMode_ == TransformEditMode::Rotation
                              ? &cubeTransform_.rotation.x
                              : &cubeTransform_.scale.x;
        break;
    case TransformAxis::Y:
        component = editMode_ == TransformEditMode::Translation
                        ? &cubeTransform_.position.y
                        : editMode_ == TransformEditMode::Rotation
                              ? &cubeTransform_.rotation.y
                              : &cubeTransform_.scale.y;
        break;
    case TransformAxis::Z:
        component = editMode_ == TransformEditMode::Translation
                        ? &cubeTransform_.position.z
                        : editMode_ == TransformEditMode::Rotation
                              ? &cubeTransform_.rotation.z
                              : &cubeTransform_.scale.z;
        break;
    }

    if (editMode_ == TransformEditMode::Translation) {
        *component += static_cast<double>(direction) * 0.25;
    } else if (editMode_ == TransformEditMode::Rotation) {
        *component += static_cast<double>(direction) * 5.0 * PI / 180.0;
    } else {
        *component = std::max(0.1,
                              *component + static_cast<double>(direction) * 0.1);
    }
}

void Renderer::orbitCamera(double deltaX, double deltaY) {
    camera_.orbit(deltaX, deltaY);
}

void Renderer::zoomCamera(double wheelDelta) {
    camera_.zoom(wheelDelta);
}

void Renderer::toggleProjection() {
    camera_.toggleProjection();
}

void Renderer::toggleLighting() {
    lightingEnabled_ = !lightingEnabled_;
}

void Renderer::adjustAmbient(int direction) {
    ambientIntensity_ = std::clamp(
        ambientIntensity_ + 0.05f * (direction < 0 ? -1.0f : 1.0f),
        0.0f, 1.0f);
}

void Renderer::adjustDiffuse(int direction) {
    diffuseIntensity_ = std::clamp(
        diffuseIntensity_ + 0.05f * (direction < 0 ? -1.0f : 1.0f),
        0.0f, 2.0f);
}

void Renderer::adjustSpecular(int direction) {
    specularIntensity_ = std::clamp(
        specularIntensity_ + 0.05f * (direction < 0 ? -1.0f : 1.0f),
        0.0f, 2.0f);
}

void Renderer::adjustShininess(int direction) {
    shininess_ = std::clamp(
        shininess_ + 4.0f * (direction < 0 ? -1.0f : 1.0f),
        1.0f, 128.0f);
}

void Renderer::adjustLightAzimuth(int direction) {
    lightAzimuth_ =
        std::remainder(lightAzimuth_ +
                           10.0 * PI / 180.0 *
                               (direction < 0 ? -1.0 : 1.0),
                       2.0 * PI);
}

void Renderer::adjustLightElevation(int direction) {
    lightElevation_ = std::clamp(
        lightElevation_ +
            10.0 * PI / 180.0 * (direction < 0 ? -1.0 : 1.0),
        -PI / 2.0, PI / 2.0);
}

void Renderer::undo() {
    if (!undoHistory_.empty()) {
        cubeTransform_ = undoHistory_.back();
        undoHistory_.pop_back();
    }
}

void Renderer::reset() {
    cubeTransform_ = initialTransform_;
    undoHistory_.clear();
    camera_.reset();
    selectedPrimitive_ = PrimitiveType::Cube;
    editMode_ = TransformEditMode::Translation;
    activeAxis_ = TransformAxis::X;
    lightingEnabled_ = true;
    ambientIntensity_ = 0.18f;
    diffuseIntensity_ = 0.75f;
    specularIntensity_ = 0.65f;
    shininess_ = 32.0f;
    lightAzimuth_ = 0.7853981633974483;
    lightElevation_ = 0.7853981633974483;
}

void Renderer::render() {
    if (width_ == 0 || height_ == 0) {
        return;
    }

    glViewport(0, 0, static_cast<GLsizei>(width_),
               static_cast<GLsizei>(height_));
    glDisable(GL_SCISSOR_TEST);

    GLint viewport[4] = {0, 0, 0, 0};
    glGetIntegerv(GL_VIEWPORT, viewport);
    const float viewportWidth = static_cast<float>(viewport[2]);
    const float viewportHeight = static_cast<float>(viewport[3]);
    if (viewportWidth <= 0.0f || viewportHeight <= 0.0f) {
        return;
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    shader_.use();
    glEnable(GL_CULL_FACE);

    const Vector3 cameraPosition = camera_.position();
    const Vector3 lightDirection{
        std::cos(lightElevation_) * std::cos(lightAzimuth_),
        std::sin(lightElevation_),
        std::cos(lightElevation_) * std::sin(lightAzimuth_)
    };
    shader_.setVector3("uCameraPosition", cameraPosition);
    shader_.setVector3("uLightDirection", lightDirection);
    shader_.setFloat("uAmbientIntensity", ambientIntensity_);
    shader_.setFloat("uDiffuseIntensity", diffuseIntensity_);
    shader_.setFloat("uSpecularIntensity", specularIntensity_);
    shader_.setFloat("uShininess", shininess_);

    const double aspectRatio =
        static_cast<double>(viewportWidth) / static_cast<double>(viewportHeight);
    shader_.setMatrix4("uView", camera_.viewMatrix());
    shader_.setMatrix4("uProjection", camera_.projectionMatrix(aspectRatio));

    shader_.setMatrix4("uModel", Matrix4::identity());
    shader_.setMatrix4("uNormalMatrix", Matrix4::identity());
    shader_.setInt("uLightingEnabled", 0);
    gridAndAxes_.draw();

    const Matrix4 modelMatrix = cubeTransform_.modelMatrix();
    shader_.setMatrix4("uModel", modelMatrix);
    shader_.setMatrix4("uNormalMatrix", cubeTransform_.normalMatrix());
    shader_.setInt("uLightingEnabled", lightingEnabled_ ? 1 : 0);
    const std::size_t selectedIndex =
        static_cast<std::size_t>(selectedPrimitive_);
    primitiveMeshes_.at(selectedIndex).draw();

    const std::vector<std::string> lines =
        hudLines(cubeTransform_, camera_, editMode_, activeAxis_,
                 selectedPrimitive_, lightingEnabled_,
                 ambientIntensity_, diffuseIntensity_,
                 specularIntensity_, shininess_,
                 lightAzimuth_, lightElevation_);
    std::size_t longestLine = 0;
    for (const std::string& line : lines) {
        longestLine = std::max(longestLine, line.size());
    }

    const float shortestDimension = std::min(viewportWidth, viewportHeight);
    const float outerMargin = std::min(10.0f, shortestDimension * 0.025f);
    const float padding = std::min(12.0f, shortestDimension * 0.025f);
    const float panelWidth =
        std::min(460.0f, viewportWidth - 2.0f * outerMargin);
    const float availableWidth = panelWidth - 2.0f * padding;
    const float availableHeight =
        viewportHeight - 2.0f * outerMargin - 2.0f * padding;
    const float pixelSize = std::min(
        {2.0f,
         availableWidth /
             (static_cast<float>(longestLine) * GLYPH_ADVANCE),
         availableHeight /
             (static_cast<float>(lines.size()) * LINE_ADVANCE)});
    const float panelHeight =
        std::min(viewportHeight - 2.0f * outerMargin,
                 static_cast<float>(lines.size()) * LINE_ADVANCE * pixelSize +
                     2.0f * padding);

    std::vector<MeshVertex> backgroundVertices;
    std::vector<std::uint32_t> backgroundIndices;
    addQuad(backgroundVertices, backgroundIndices,
            outerMargin, outerMargin,
            outerMargin + panelWidth, outerMargin + panelHeight,
            {{0.055f, 0.065f, 0.085f}});
    convertScreenToClipSpace(
        backgroundVertices, viewportWidth, viewportHeight);
    hudBackground_.update(backgroundVertices, backgroundIndices);

    std::vector<MeshVertex> textVertices;
    std::vector<std::uint32_t> textIndices;
    appendText(textVertices, textIndices, lines,
               outerMargin + padding + pixelSize,
               outerMargin + padding + pixelSize,
               pixelSize);
    convertScreenToClipSpace(textVertices, viewportWidth, viewportHeight);
    hudText_.update(textVertices, textIndices);

    shader_.setMatrix4("uModel", Matrix4::identity());
    shader_.setMatrix4("uNormalMatrix", Matrix4::identity());
    shader_.setMatrix4("uView", Matrix4::identity());
    shader_.setMatrix4("uProjection", Matrix4::identity());
    shader_.setInt("uLightingEnabled", 0);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendColor(0.0f, 0.0f, 0.0f, 0.82f);
    glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
    hudBackground_.draw();
    glDisable(GL_BLEND);
    hudText_.draw();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
}
