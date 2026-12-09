#pragma once

#include "Matrix4.hpp"

enum class ProjectionMode {
    Perspective,
    Orthographic
};

class Camera {
private:
    Vector3 target_;
    double yaw_;
    double pitch_;
    double distance_;
    ProjectionMode projectionMode_;

public:
    Camera();

    Vector3 position() const;
    Matrix4 viewMatrix() const;
    Matrix4 projectionMatrix(double aspectRatio) const;
    ProjectionMode projectionMode() const;
    double distance() const;

    void orbit(double deltaX, double deltaY);
    void zoom(double wheelDelta);
    void toggleProjection();
    void reset();
};
