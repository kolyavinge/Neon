#version 460 core

out float Lifetime;
out vec3 CenterPositionView;
out vec3 PositionView;
out vec3 Color;
out float ParticleSize;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

const int dataElementsCount = 5; // есть в Particles.h
layout (std430, binding = 1) readonly buffer particlesDataBuffer {
    float particlesData[];
};

uniform struct Material {
    float ambient;
    float diffuse;
} material;

uniform struct {
    vec3 directionView;
    vec3 color;
} globalLight;

const int maxLightsCount = 20; // есть в ParticleShaderProgram
uniform struct {
    vec3 positionView;
    vec3 directionView;
    vec3 color;
    float maxDistance;
} lights[maxLightsCount];
uniform int lightsCount;

uniform bool isLightEnabled;

const float cos45 = 0.70710678118;
const vec3 circleVertices[] = vec3[24]
(
    vec3(0.0, 0.0, 0.0), vec3(   0.0,    1.0, 0.0), vec3(-cos45,  cos45, 0.0),
    vec3(0.0, 0.0, 0.0), vec3(-cos45,  cos45, 0.0), vec3(  -1.0,    0.0, 0.0),
    vec3(0.0, 0.0, 0.0), vec3(  -1.0,    0.0, 0.0), vec3(-cos45, -cos45, 0.0),
    vec3(0.0, 0.0, 0.0), vec3(-cos45, -cos45, 0.0), vec3(   0.0,   -1.0, 0.0),
    vec3(0.0, 0.0, 0.0), vec3(   0.0,   -1.0, 0.0), vec3( cos45, -cos45, 0.0),
    vec3(0.0, 0.0, 0.0), vec3( cos45, -cos45, 0.0), vec3(   1.0,    0.0, 0.0),
    vec3(0.0, 0.0, 0.0), vec3(   1.0,    0.0, 0.0), vec3( cos45,  cos45, 0.0),
    vec3(0.0, 0.0, 0.0), vec3( cos45,  cos45, 0.0), vec3(   0.0,    1.0, 0.0)
);

void calculateGlobalLightColor(vec3 normalView, inout vec3 ambient, inout vec3 diffuse) {
    vec3 s = -globalLight.directionView;
    float sDotN = max(dot(s, normalView), 0.0);
    ambient += globalLight.color * material.ambient;
    diffuse += globalLight.color * material.diffuse * sDotN;
}

void calculateLightColor(vec3 normalView, int lightIndex, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular) {
    vec3 lightDirection = lights[lightIndex].positionView - PositionView;
    float lightDistance = length(lightDirection);
    if (lightDistance > lights[lightIndex].maxDistance) return;
    vec3 s = normalize(lightDirection);
    vec3 colorIntensity = lights[lightIndex].color / (lightDistance * lightDistance) * max(dot(-s, lights[lightIndex].directionView), 0.0);
    float sDotN = max(dot(s, normalView), 0.0);
    ambient += colorIntensity * material.ambient;
    diffuse += colorIntensity * material.diffuse * sDotN;
}

void main() {
    Lifetime = particlesData[gl_InstanceID * dataElementsCount];
    if (Lifetime == 0.0) return;

    vec4 position = vec4(
        particlesData[gl_InstanceID * dataElementsCount + 1],
        particlesData[gl_InstanceID * dataElementsCount + 2],
        particlesData[gl_InstanceID * dataElementsCount + 3],
        1.0);
    CenterPositionView = (viewMatrix * position).xyz;
    ParticleSize = particlesData[gl_InstanceID * dataElementsCount + 4];
    PositionView = CenterPositionView + circleVertices[gl_VertexID] * ParticleSize;
    gl_Position = projectionMatrix * vec4(PositionView, 1.0);

    if (isLightEnabled) {
        mat3 normalMatrix = mat3(viewMatrix);
        vec3 normalView = normalize(normalMatrix * vec3(0.0, 0.0, -1.0));
        vec3 ambient = vec3(0.0), diffuse = vec3(0.0), specular = vec3(0.0);
        calculateGlobalLightColor(normalView, ambient, diffuse);
        for (int lightIndex = 0; lightIndex < lightsCount; lightIndex++) {
            calculateLightColor(normalView, lightIndex, ambient, diffuse, specular);
        }
        Color = vec3(5.0) * vec3(diffuse + specular + ambient);
    } else {
        Color = vec3(0.0);
    }
}
