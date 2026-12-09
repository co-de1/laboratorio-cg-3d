#version 330 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat4 uNormalMatrix;

out vec3 vertexColor;
out vec3 fragmentPosition;
out vec3 fragmentNormal;

void main() {
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);
    fragmentPosition = worldPosition.xyz;
    fragmentNormal = normalize(mat3(uNormalMatrix) * aNormal);
    vertexColor = aColor;
    gl_Position = uProjection * uView * worldPosition;
}
