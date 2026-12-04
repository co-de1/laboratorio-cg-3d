#include "Matrix3.hpp"
#include "TransformState.hpp"

#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {

constexpr double PI = 3.14159265358979323846;

bool near(double a, double b, double tolerance = 1e-9) {
    return std::abs(a - b) <= tolerance;
}

bool pointNear(const std::array<double, 3>& actual,
               const std::array<double, 3>& expected) {
    for (std::size_t i = 0; i < actual.size(); ++i) {
        if (!near(actual[i], expected[i])) {
            return false;
        }
    }
    return true;
}

void requirePoint(const Matrix3& matrix,
                  const std::array<double, 3>& input,
                  const std::array<double, 3>& expected,
                  const char* testName) {
    if (!pointNear(matrix * input, expected)) {
        std::cerr << "Falhou: " << testName << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void requireVerticesEqual(
    const std::array<std::array<double, 3>, 3>& actual,
    const std::array<std::array<double, 3>, 3>& expected,
    const char* testName) {
    for (std::size_t i = 0; i < actual.size(); ++i) {
        if (!pointNear(actual[i], expected[i])) {
            std::cerr << "Falhou: " << testName << " no vertice "
                      << i + 1 << '\n';
            std::exit(EXIT_FAILURE);
        }
    }
}

void requireIdentity(const Matrix3& matrix, const char* testName) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const double expected = i == j ? 1.0 : 0.0;
            if (!near(matrix.at(i, j), expected)) {
                std::cerr << "Falhou: " << testName << '\n';
                std::exit(EXIT_FAILURE);
            }
        }
    }
}

void testIdentity() {
    Matrix3 identity = Matrix3::identity();
    requirePoint(identity, {2.0, 3.0, 1.0}, {2.0, 3.0, 1.0},
                 "identidade");
}

void testTranslation() {
    requirePoint(Matrix3::translation(2.0, -1.0),
                 {3.0, 4.0, 1.0}, {5.0, 3.0, 1.0},
                 "translacao");
}

void testRotation() {
    requirePoint(Matrix3::rotation(PI / 2.0),
                 {1.0, 0.0, 1.0}, {0.0, 1.0, 1.0},
                 "rotacao de 90 graus");
    requirePoint(Matrix3::rotation(PI),
                 {1.0, 2.0, 1.0}, {-1.0, -2.0, 1.0},
                 "rotacao de 180 graus");
}

void testScale() {
    requirePoint(Matrix3::scale(2.0, 2.0),
                 {3.0, -2.0, 1.0}, {6.0, -4.0, 1.0},
                 "escala uniforme");
    requirePoint(Matrix3::scale(2.0, 3.0),
                 {1.0, 2.0, 1.0}, {2.0, 6.0, 1.0},
                 "escala nao uniforme");
}

void testReflections() {
    requirePoint(Matrix3::reflectionX(),
                 {3.0, 2.0, 1.0}, {3.0, -2.0, 1.0},
                 "reflexao no eixo X");
    requirePoint(Matrix3::reflectionY(),
                 {3.0, 2.0, 1.0}, {-3.0, 2.0, 1.0},
                 "reflexao no eixo Y");
}

void testShear() {
    requirePoint(Matrix3::shear(1.0, 0.0),
                 {2.0, 3.0, 1.0}, {5.0, 3.0, 1.0},
                 "cisalhamento horizontal");
    requirePoint(Matrix3::shear(0.0, 2.0),
                 {2.0, 3.0, 1.0}, {2.0, 7.0, 1.0},
                 "cisalhamento vertical");
}

void testMatrixMultiplication() {
    Matrix3 translation = Matrix3::translation(2.0, 0.0);
    Matrix3 rotation = Matrix3::rotation(PI / 2.0);
    Matrix3 composed = translation * rotation;

    requirePoint(composed, {1.0, 0.0, 1.0}, {2.0, 1.0, 1.0},
                 "composicao T(2,0) * R(90)");

    Matrix3 reverse = rotation * translation;
    requirePoint(reverse, {1.0, 0.0, 1.0}, {0.0, 3.0, 1.0},
                 "composicao R(90) * T(2,0)");

    requirePoint(rotation * Matrix3::translation(2.0, 0.0),
                 {1.0, 0.0, 1.0}, {0.0, 3.0, 1.0},
                 "ordem das transformacoes");
}

void testRequiredCompositionCases() {
    const Matrix3 rotation = Matrix3::rotation(PI / 2.0);
    const Matrix3 translation = Matrix3::translation(2.0, 0.0);

    requirePoint(rotation, {1.0, 0.0, 1.0}, {0.0, 1.0, 1.0},
                 "R(90) * P");
    requirePoint(translation * rotation,
                 {1.0, 0.0, 1.0}, {2.0, 1.0, 1.0},
                 "T(2,0) * R(90) * P");
    requirePoint(rotation * translation,
                 {1.0, 0.0, 1.0}, {0.0, 3.0, 1.0},
                 "R(90) * T(2,0) * P com ponto (1,0)");
}

void testTransformStateCompositionAndReset() {
    TransformState state;
    state.selectedType = TransformType::Rotation;
    state.rotationDegrees = 90.0;
    state.addSelectedOperation();
    state.selectedType = TransformType::Translation;
    state.tx = 2.0;
    state.ty = 0.0;
    state.addSelectedOperation();

    requirePoint(state.getResult(), {1.0, 0.0, 1.0},
                 {2.0, 1.0, 1.0},
                 "estado T apos R");

    state.reset();
    if (state.getOperations().size() != 0) {
        std::cerr << "Falhou: reset nao removeu operacoes\n";
        std::exit(EXIT_FAILURE);
    }
    if (state.selectedType != TransformType::Translation) {
        std::cerr << "Falhou: reset nao restaurou o tipo selecionado\n";
        std::exit(EXIT_FAILURE);
    }
    if (state.tx != 0.0 || state.ty != 0.0 ||
        state.rotationDegrees != 0.0 ||
        state.sx != 1.0 || state.sy != 1.0 ||
        state.shx != 0.0 || state.shy != 0.0) {
        std::cerr << "Falhou: reset nao restaurou parametros\n";
        std::exit(EXIT_FAILURE);
    }
    requireIdentity(state.getResult(), "reset da matriz");
    requireVerticesEqual(state.getTransformedVertices(),
                         state.getOriginalVertices(),
                         "reset dos vertices");
}

void testUndoSingleOperation() {
    TransformState state;
    state.selectedType = TransformType::Translation;
    state.tx = 2.0;
    state.ty = -1.0;
    state.addSelectedOperation();

    state.undo();

    if (!state.getOperations().empty()) {
        std::cerr << "Falhou: undo nao removeu a unica operacao\n";
        std::exit(EXIT_FAILURE);
    }
    if (state.tx != 2.0 || state.ty != -1.0) {
        std::cerr << "Falhou: undo alterou parametros da proxima operacao\n";
        std::exit(EXIT_FAILURE);
    }
    requireIdentity(state.getResult(), "undo de uma unica operacao");
    requireVerticesEqual(state.getTransformedVertices(),
                         state.getOriginalVertices(),
                         "undo de uma unica operacao");
}

void testUndoTwoOperations() {
    TransformState state;

    state.selectedType = TransformType::Scale;
    state.sx = 2.0;
    state.sy = 3.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Shear;
    state.shx = 1.0;
    state.shy = 0.5;
    state.addSelectedOperation();

    state.undo();

    if (state.getOperations().size() != 1) {
        std::cerr << "Falhou: undo nao deixou uma operacao no historico\n";
        std::exit(EXIT_FAILURE);
    }
    requirePoint(state.getResult(), {1.0, 2.0, 1.0},
                 {2.0, 6.0, 1.0},
                 "undo de duas operacoes");
}

void testUndoOnEmptyHistory() {
    TransformState state;
    state.undo();

    if (!state.getOperations().empty()) {
        std::cerr << "Falhou: undo alterou um historico vazio\n";
        std::exit(EXIT_FAILURE);
    }
    requireIdentity(state.getResult(), "undo em historico vazio");
    requireVerticesEqual(state.getTransformedVertices(),
                         state.getOriginalVertices(),
                         "undo em historico vazio");
}

void testUndoAfterTranslationAndRotation() {
    TransformState state;

    state.selectedType = TransformType::Translation;
    state.tx = 2.0;
    state.ty = 0.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Rotation;
    state.rotationDegrees = 90.0;
    state.addSelectedOperation();

    state.undo();

    requirePoint(state.getResult(), {1.0, 0.0, 1.0},
                 {3.0, 0.0, 1.0},
                 "undo apos translacao e rotacao");
    requireVerticesEqual(
        state.getTransformedVertices(),
        {{{2.0, 0.0, 1.0},
          {5.0, 0.0, 1.0},
          {3.5, 2.0, 1.0}}},
        "todos os vertices apos undo");
}

void testUndoAfterScaleAndShear() {
    TransformState state;

    state.selectedType = TransformType::Scale;
    state.sx = 2.0;
    state.sy = 3.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Shear;
    state.shx = 1.0;
    state.shy = 0.0;
    state.addSelectedOperation();

    state.undo();

    requirePoint(state.getResult(), {1.0, 2.0, 1.0},
                 {2.0, 6.0, 1.0},
                 "undo apos escala e cisalhamento");
    requireVerticesEqual(
        state.getTransformedVertices(),
        {{{0.0, 0.0, 1.0},
          {6.0, 0.0, 1.0},
          {3.0, 6.0, 1.0}}},
        "vertices apos undo escala/cisalhamento");
}

void testTranslationAndScaleComposition() {
    TransformState state;

    state.selectedType = TransformType::Scale;
    state.sx = 2.0;
    state.sy = 3.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Translation;
    state.tx = 4.0;
    state.ty = -1.0;
    state.addSelectedOperation();

    requirePoint(state.getResult(), {1.0, 2.0, 1.0},
                 {6.0, 5.0, 1.0},
                 "composicao translacao e escala");
}

void testRotationAndReflectionComposition() {
    TransformState state;

    state.selectedType = TransformType::ReflectionY;
    state.addSelectedOperation();

    state.selectedType = TransformType::Rotation;
    state.rotationDegrees = 90.0;
    state.addSelectedOperation();

    requirePoint(state.getResult(), {1.0, 0.0, 1.0},
                 {0.0, -1.0, 1.0},
                 "composicao rotacao e reflexao");
}

void testHorizontalAndVerticalShearComposition() {
    TransformState state;

    state.selectedType = TransformType::Shear;
    state.shx = 1.0;
    state.shy = 0.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Shear;
    state.shx = 0.0;
    state.shy = 2.0;
    state.addSelectedOperation();

    requirePoint(state.getResult(), {2.0, 3.0, 1.0},
                 {5.0, 13.0, 1.0},
                 "composicao cisalhamentos horizontal e vertical");
}

void testThreeOperationComposition() {
    TransformState state;

    state.selectedType = TransformType::Scale;
    state.sx = 2.0;
    state.sy = 2.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Rotation;
    state.rotationDegrees = 90.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Translation;
    state.tx = 3.0;
    state.ty = 1.0;
    state.addSelectedOperation();

    requirePoint(state.getResult(), {1.0, 2.0, 1.0},
                 { -1.0, 3.0, 1.0 },
                 "composicao com tres operacoes");
}

void testResetAfterSeveralOperations() {
    TransformState state;

    state.selectedType = TransformType::Translation;
    state.tx = 4.0;
    state.ty = 2.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Scale;
    state.sx = 2.0;
    state.sy = 3.0;
    state.addSelectedOperation();

    state.selectedType = TransformType::Shear;
    state.shx = 1.0;
    state.shy = 0.0;
    state.addSelectedOperation();

    state.reset();

    if (!state.getOperations().empty()) {
        std::cerr << "Falhou: reset apos varias operacoes deixou historico\n";
        std::exit(EXIT_FAILURE);
    }
    requireIdentity(state.getResult(),
                    "reset apos varias operacoes");
    requireVerticesEqual(state.getTransformedVertices(),
                         state.getOriginalVertices(),
                         "vertices apos reset apos varias operacoes");
}

} // namespace

int main() {
    testIdentity();
    testTranslation();
    testRotation();
    testScale();
    testReflections();
    testShear();
    testMatrixMultiplication();
    testRequiredCompositionCases();
    testTransformStateCompositionAndReset();
    testUndoSingleOperation();
    testUndoTwoOperations();
    testUndoOnEmptyHistory();
    testUndoAfterTranslationAndRotation();
    testUndoAfterScaleAndShear();
    testTranslationAndScaleComposition();
    testRotationAndReflectionComposition();
    testHorizontalAndVerticalShearComposition();
    testThreeOperationComposition();
    testResetAfterSeveralOperations();

    std::cout << "Todos os testes de matriz passaram.\n";
    return EXIT_SUCCESS;
}
