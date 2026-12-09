#include "Camera.hpp"
#include "Matrix4.hpp"
#include "Transform3D.hpp"
#include "Vector3.hpp"

#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {

constexpr double PI = 3.14159265358979323846;

bool near(double actual, double expected, double tolerance = 1e-9) {
    return std::abs(actual - expected) <= tolerance;
}

void require(bool condition, const char* testName) {
    if (!condition) {
        std::cerr << "Falhou: " << testName << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void requireVector(const Vector3& actual,
                   const Vector3& expected,
                   const char* testName) {
    require(near(actual.x, expected.x) &&
                near(actual.y, expected.y) &&
                near(actual.z, expected.z),
            testName);
}

template <typename Function>
void requireThrows(const Function& function, const char* testName) {
    bool threw = false;
    try {
        function();
    } catch (const std::exception&) {
        threw = true;
    }
    require(threw, testName);
}

void testVector3() {
    const Vector3 a(1.0, 2.0, 3.0);
    const Vector3 b(-2.0, 1.0, 4.0);
    requireVector(a + b, {-1.0, 3.0, 7.0}, "soma de vetores");
    requireVector(a - b, {3.0, 1.0, -1.0}, "subtracao de vetores");
    requireVector(a * 2.0, {2.0, 4.0, 6.0}, "escalar a direita");
    requireVector(2.0 * a, {2.0, 4.0, 6.0}, "escalar a esquerda");
    require(near(a.length(), std::sqrt(14.0)), "comprimento do vetor");
    requireVector(Vector3(0.0, 3.0, 4.0).normalized(),
                  {0.0, 0.6, 0.8},
                  "normalizacao");
    require(near(a.dot(b), 12.0), "produto escalar");
    requireVector(a.cross(b), {5.0, -10.0, 5.0}, "produto vetorial");
    requireThrows([] { Vector3().normalized(); },
                  "normalizacao de vetor nulo");
}

void testMatrixBasicsAndRotations() {
    const Vector3 point(1.0, 2.0, 3.0);
    requireVector(Matrix4::identity().transformPoint(point),
                  point,
                  "identidade");
    requireVector(Matrix4::translation(2.0, -1.0, 4.0).transformPoint(point),
                  {3.0, 1.0, 7.0},
                  "translacao 3D");
    requireVector(Matrix4::scale(2.0, 3.0, 4.0).transformPoint(point),
                  {2.0, 6.0, 12.0},
                  "escala 3D");
    requireVector(Matrix4::rotationX(PI / 2.0).transformPoint({0.0, 1.0, 0.0}),
                  {0.0, 0.0, 1.0},
                  "rotacao X");
    requireVector(Matrix4::rotationY(PI / 2.0).transformPoint({0.0, 0.0, 1.0}),
                  {1.0, 0.0, 0.0},
                  "rotacao Y");
    requireVector(Matrix4::rotationZ(PI / 2.0).transformPoint({1.0, 0.0, 0.0}),
                  {0.0, 1.0, 0.0},
                  "rotacao Z");
}

void testMultiplicationAndHomogeneousVector() {
    const Matrix4 composed =
        Matrix4::translation(2.0, 0.0, 0.0) *
        Matrix4::rotationZ(PI / 2.0);
    requireVector(composed.transformPoint({1.0, 0.0, 0.0}),
                  {2.0, 1.0, 0.0},
                  "composicao e ordem");

    const std::array<double, 4> transformed =
        Matrix4::translation(2.0, 3.0, 4.0) *
        std::array<double, 4>{1.0, 2.0, 3.0, 1.0};
    require(near(transformed[0], 3.0) && near(transformed[1], 5.0) &&
                near(transformed[2], 7.0) && near(transformed[3], 1.0),
            "vetor homogeneo");
}

void testLookAt() {
    const Matrix4 view =
        Matrix4::lookAt({0.0, 0.0, 5.0}, {0.0, 0.0, 0.0}, {0.0, 1.0, 0.0});
    requireVector(view.transformPoint({0.0, 0.0, 0.0}),
                  {0.0, 0.0, -5.0},
                  "camera lookAt");
    requireThrows(
        [] { Matrix4::lookAt({0.0, 0.0, 0.0},
                             {0.0, 0.0, 0.0},
                             {0.0, 1.0, 0.0}); },
        "lookAt eye equals target");
}

void testProjection() {
    const Matrix4 perspective =
        Matrix4::perspective(PI / 2.0, 1.0, 1.0, 10.0);
    const auto nearPoint =
        perspective * std::array<double, 4>{0.0, 0.0, -1.0, 1.0};
    const auto farPoint =
        perspective * std::array<double, 4>{0.0, 0.0, -10.0, 1.0};
    require(near(nearPoint[2] / nearPoint[3], -1.0),
            "profundidade do plano proximo");
    require(near(farPoint[2] / farPoint[3], 1.0),
            "profundidade do plano distante");
    requireThrows(
        [] { Matrix4::perspective(PI, 1.0, 1.0, 10.0); },
        "campo de visao invalido");

    const Matrix4 orthographic =
        Matrix4::orthographic(-2.0, 2.0, -1.0, 1.0, 1.0, 10.0);
    requireVector(orthographic.transformPoint({2.0, 1.0, -1.0}),
                  {1.0, 1.0, -1.0},
                  "limite ortografico proximo");
    requireVector(orthographic.transformPoint({0.0, 0.0, -10.0}),
                  {0.0, 0.0, 1.0},
                  "plano ortografico distante");
    requireThrows(
        [] { Matrix4::orthographic(1.0, 1.0, -1.0, 1.0, 1.0, 10.0); },
        "limites ortograficos invalidos");
}

void testTransform3D() {
    Transform3D transform;
    transform.position = {2.0, 0.0, 0.0};
    transform.rotation.z = PI / 2.0;
    transform.scale = {2.0, 2.0, 2.0};
    requireVector(transform.modelMatrix().transformPoint({1.0, 0.0, 0.0}),
                  {2.0, 2.0, 0.0},
                  "matriz Model");

    Transform3D translation;
    translation.position = {2.0, -3.0, 4.0};
    requireVector(translation.modelMatrix().transformPoint({1.0, 2.0, 3.0}),
                  {3.0, -1.0, 7.0},
                  "translacao composta nos eixos XYZ");

    Transform3D rotationX;
    rotationX.rotation.x = PI / 2.0;
    requireVector(rotationX.modelMatrix().transformPoint({0.0, 1.0, 0.0}),
                  {0.0, 0.0, 1.0},
                  "rotacao X na matriz Model");

    Transform3D rotationY;
    rotationY.rotation.y = PI / 2.0;
    requireVector(rotationY.modelMatrix().transformPoint({0.0, 0.0, 1.0}),
                  {1.0, 0.0, 0.0},
                  "rotacao Y na matriz Model");

    Transform3D rotationZ;
    rotationZ.rotation.z = PI / 2.0;
    requireVector(rotationZ.modelMatrix().transformPoint({1.0, 0.0, 0.0}),
                  {0.0, 1.0, 0.0},
                  "rotacao Z na matriz Model");

    Transform3D scale;
    scale.scale = {2.0, 3.0, 4.0};
    requireVector(scale.modelMatrix().transformPoint({1.0, 2.0, 3.0}),
                  {2.0, 6.0, 12.0},
                  "escala composta nos eixos XYZ");

    Transform3D nonUniform;
    nonUniform.scale = {2.0, 3.0, 4.0};
    const Matrix4 normalMatrix = nonUniform.normalMatrix();
    const Vector3 transformedNormal =
        normalMatrix.transformDirection({1.0, 1.0, 0.0}).normalized();
    requireVector(transformedNormal, {3.0 / std::sqrt(13.0),
                                      2.0 / std::sqrt(13.0),
                                      0.0},
                  "matriz normal com escala nao uniforme");

    const Matrix4 identityNormal = Matrix4::identity();
    requireVector(identityNormal.transformDirection({1.0, 0.0, 0.0}),
                  {1.0, 0.0, 0.0},
                  "matriz normal identidade");
}

void testCameraOrbitZoomAndProjection() {
    Camera camera;
    const Vector3 initialPosition = camera.position();
    requireVector(initialPosition, {6.0, 5.0, 8.0}, "posicao inicial da camera");

    camera.orbit(80.0, 30.0);
    const Vector3 orbitedPosition = camera.position();
    require(!near(orbitedPosition.x, initialPosition.x) ||
                !near(orbitedPosition.y, initialPosition.y) ||
                !near(orbitedPosition.z, initialPosition.z),
            "orbita altera a posicao da camera");

    const double originalDistance = camera.distance();
    camera.zoom(1.0);
    require(camera.distance() < originalDistance, "scroll aproxima a camera");
    camera.zoom(1000.0);
    require(near(camera.distance(), 2.5), "limite minimo do zoom");
    camera.zoom(-1000.0);
    require(near(camera.distance(), 50.0), "limite maximo do zoom");

    const Matrix4 perspective = camera.projectionMatrix(1.5);
    require(camera.projectionMode() == ProjectionMode::Perspective,
            "projecao perspectiva inicial");
    camera.toggleProjection();
    const Matrix4 orthographic = camera.projectionMatrix(1.5);
    require(camera.projectionMode() == ProjectionMode::Orthographic,
            "alternancia para projecao ortografica");
    require(!near(perspective.at(3, 3), orthographic.at(3, 3)),
            "matrizes perspectiva e ortografica distintas");

    camera.orbit(0.0, 100000.0);
    const Vector3 clampedOrbitPosition = camera.position();
    require(std::isfinite(clampedOrbitPosition.x) &&
                std::isfinite(clampedOrbitPosition.y) &&
                std::isfinite(clampedOrbitPosition.z),
            "orbita limita a inclinacao nos polos");

    camera.reset();
    require(camera.projectionMode() == ProjectionMode::Perspective,
            "reset da camera restaura perspectiva");
    require(near(camera.distance(), 11.180339887498949),
            "reset da camera restaura distancia");
}

} // namespace

int main() {
    testVector3();
    testMatrixBasicsAndRotations();
    testMultiplicationAndHomogeneousVector();
    testLookAt();
    testProjection();
    testTransform3D();
    testCameraOrbitZoomAndProjection();
    std::cout << "Todos os testes 3D passaram.\n";
    return EXIT_SUCCESS;
}
