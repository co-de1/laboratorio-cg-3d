#pragma once

#include "Camera.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"
#include "Transform3D.hpp"

#include <string>
#include <vector>

enum class TransformEditMode {
    Translation,
    Rotation,
    Scale
};

enum class TransformAxis {
    X,
    Y,
    Z
};

class Renderer {
private:
    Shader shader_;
    std::vector<Mesh> primitiveMeshes_;
    Mesh gridAndAxes_;
    Mesh hudBackground_;
    Mesh hudText_;
    Transform3D initialTransform_;
    Transform3D cubeTransform_;
    Camera camera_;
    std::vector<Transform3D> undoHistory_;
    TransformEditMode editMode_;
    TransformAxis activeAxis_;
    PrimitiveType selectedPrimitive_;
    bool lightingEnabled_;
    float ambientIntensity_;
    float diffuseIntensity_;
    float specularIntensity_;
    float shininess_;
    double lightAzimuth_;
    double lightElevation_;
    unsigned int width_;
    unsigned int height_;

public:
    Renderer(unsigned int width,
             unsigned int height,
             const std::string& vertexShaderPath,
             const std::string& fragmentShaderPath);

    void resize(unsigned int width, unsigned int height);
    void setEditMode(TransformEditMode mode);
    void setActiveAxis(TransformAxis axis);
    void nextPrimitive();
    void adjustTransform(int direction);
    void orbitCamera(double deltaX, double deltaY);
    void zoomCamera(double wheelDelta);
    void toggleProjection();
    void toggleLighting();
    void adjustAmbient(int direction);
    void adjustDiffuse(int direction);
    void adjustSpecular(int direction);
    void adjustShininess(int direction);
    void adjustLightAzimuth(int direction);
    void adjustLightElevation(int direction);
    void undo();
    void reset();
    void render();
};
