#include "Camera.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr double FIELD_OF_VIEW = PI / 4.0;
constexpr double MIN_DISTANCE = 2.5;
constexpr double MAX_DISTANCE = 50.0;
constexpr double ORBIT_SENSITIVITY = 0.005;
constexpr double ZOOM_SENSITIVITY = 0.12;
constexpr double MAX_PITCH = PI / 2.0 - 0.01;

} // namespace

Camera::Camera()
    : target_(0.0, 0.0, 0.0),
      yaw_(0.6435011087932844),
      pitch_(0.4636476090008061),
      distance_(11.180339887498949),
      projectionMode_(ProjectionMode::Perspective) {
}

Vector3 Camera::position() const {
    const double horizontalDistance = distance_ * std::cos(pitch_);
    return {target_.x + horizontalDistance * std::sin(yaw_),
            target_.y + distance_ * std::sin(pitch_),
            target_.z + horizontalDistance * std::cos(yaw_)};
}

Matrix4 Camera::viewMatrix() const {
    return Matrix4::lookAt(position(), target_, {0.0, 1.0, 0.0});
}

Matrix4 Camera::projectionMatrix(double aspectRatio) const {
    if (!std::isfinite(aspectRatio) || aspectRatio <= 0.0) {
        throw std::invalid_argument("Proporcao da camera deve ser positiva");
    }
    if (projectionMode_ == ProjectionMode::Perspective) {
        return Matrix4::perspective(FIELD_OF_VIEW, aspectRatio, 0.1, 100.0);
    }

    const double halfHeight = distance_ * std::tan(FIELD_OF_VIEW / 2.0);
    const double halfWidth = halfHeight * aspectRatio;
    return Matrix4::orthographic(-halfWidth, halfWidth,
                                 -halfHeight, halfHeight,
                                 0.1, 100.0);
}

ProjectionMode Camera::projectionMode() const {
    return projectionMode_;
}

double Camera::distance() const {
    return distance_;
}

void Camera::orbit(double deltaX, double deltaY) {
    if (!std::isfinite(deltaX) || !std::isfinite(deltaY)) {
        throw std::invalid_argument("Movimento da camera deve ser finito");
    }

    yaw_ = std::remainder(yaw_ - deltaX * ORBIT_SENSITIVITY, 2.0 * PI);
    pitch_ = std::clamp(pitch_ - deltaY * ORBIT_SENSITIVITY,
                        -MAX_PITCH, MAX_PITCH);
}

void Camera::zoom(double wheelDelta) {
    if (!std::isfinite(wheelDelta)) {
        throw std::invalid_argument("Zoom da camera deve ser finito");
    }

    distance_ = std::clamp(distance_ * std::exp(-wheelDelta * ZOOM_SENSITIVITY),
                           MIN_DISTANCE, MAX_DISTANCE);
}

void Camera::toggleProjection() {
    projectionMode_ = projectionMode_ == ProjectionMode::Perspective
                          ? ProjectionMode::Orthographic
                          : ProjectionMode::Perspective;
}

void Camera::reset() {
    target_ = {0.0, 0.0, 0.0};
    yaw_ = 0.6435011087932844;
    pitch_ = 0.4636476090008061;
    distance_ = 11.180339887498949;
    projectionMode_ = ProjectionMode::Perspective;
}
