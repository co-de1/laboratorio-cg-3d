#version 330 core

in vec3 vertexColor;
in vec3 fragmentPosition;
in vec3 fragmentNormal;
out vec4 FragColor;

uniform bool uLightingEnabled;
uniform vec3 uCameraPosition;
uniform vec3 uLightDirection;
uniform float uAmbientIntensity;
uniform float uDiffuseIntensity;
uniform float uSpecularIntensity;
uniform float uShininess;

void main() {
    if (!uLightingEnabled) {
        FragColor = vec4(vertexColor, 1.0);
        return;
    }

    vec3 normal = normalize(fragmentNormal);
    vec3 lightDirection = normalize(uLightDirection);
    vec3 viewDirection =
        normalize(uCameraPosition - fragmentPosition);
    vec3 reflectionDirection =
        reflect(-lightDirection, normal);

    float diffuseStrength =
        max(dot(normal, lightDirection), 0.0);
    float specularStrength =
        pow(max(dot(viewDirection, reflectionDirection), 0.0),
            uShininess);

    vec3 ambient = uAmbientIntensity * vertexColor;
    vec3 diffuse =
        uDiffuseIntensity * diffuseStrength * vertexColor;
    vec3 specular =
        uSpecularIntensity * specularStrength * vec3(1.0);

    FragColor = vec4(ambient + diffuse + specular, 1.0);
}
