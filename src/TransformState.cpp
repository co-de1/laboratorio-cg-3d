#include "TransformState.hpp"

TransformState::TransformState()
    : originalVertices{{{0.0, 0.0, 1.0},
                        {3.0, 0.0, 1.0},
                        {1.5, 2.0, 1.0}}},
      transformedVertices(originalVertices),
      result(Matrix3::identity()) {
}

void TransformState::reset() {
    originalVertices = {{{0.0, 0.0, 1.0},
                         {3.0, 0.0, 1.0},
                         {1.5, 2.0, 1.0}}};
    selectedType = TransformType::Translation;
    tx = ty = 0.0;
    rotationDegrees = 0.0;
    sx = sy = 1.0;
    shx = shy = 0.0;
    operations.clear();
    recompute();
}

void TransformState::addSelectedOperation() {
    switch (selectedType) {
    case TransformType::Translation:
        operations.push_back({selectedType, tx, ty});
        break;
    case TransformType::Rotation:
        operations.push_back({selectedType, rotationDegrees, 0.0});
        break;
    case TransformType::Scale:
        operations.push_back({selectedType, sx, sy});
        break;
    case TransformType::ReflectionX:
        operations.push_back({selectedType, 0.0, 0.0});
        break;
    case TransformType::ReflectionY:
        operations.push_back({selectedType, 0.0, 0.0});
        break;
    case TransformType::Shear:
        operations.push_back({selectedType, shx, shy});
        break;
    }

    recompute();
}

void TransformState::undo() {
    if (!operations.empty()) {
        operations.pop_back();
        recompute();
    }
}

void TransformState::recompute() {
    result = Matrix3::identity();

    // Percorrer da primeira operação para a última mantém
    // result = ultima * ... * segunda * primeira.
    for (const TransformOperation& operation : operations) {
        Matrix3 next = Matrix3::identity();

        switch (operation.type) {
        case TransformType::Translation:
            next = Matrix3::translation(operation.first, operation.second);
            break;
        case TransformType::Rotation: {
            constexpr double pi = 3.14159265358979323846;
            next = Matrix3::rotation(operation.first * pi / 180.0);
            break;
        }
        case TransformType::Scale:
            next = Matrix3::scale(operation.first, operation.second);
            break;
        case TransformType::ReflectionX:
            next = Matrix3::reflectionX();
            break;
        case TransformType::ReflectionY:
            next = Matrix3::reflectionY();
            break;
        case TransformType::Shear:
            next = Matrix3::shear(operation.first, operation.second);
            break;
        }

        result = next * result;
    }

    for (std::size_t i = 0; i < originalVertices.size(); ++i) {
        transformedVertices[i] = result * originalVertices[i];
    }
}

const Matrix3& TransformState::getResult() const {
    return result;
}

const std::array<std::array<double, 3>, 3>& TransformState::getOriginalVertices() const {
    return originalVertices;
}

const std::array<std::array<double, 3>, 3>& TransformState::getTransformedVertices() const {
    return transformedVertices;
}

const std::vector<TransformOperation>& TransformState::getOperations() const {
    return operations;
}
