#version 460 core

out float Lifetime;
out vec3 CenterPositionView;
out vec3 PositionView;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform float particleSize;

const int dataElementsCount = 4;
layout (std430, binding = 1) readonly buffer particlesDataBuffer {
    float particlesData[];
};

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

void main() {
    Lifetime = particlesData[gl_InstanceID * dataElementsCount];
    if (Lifetime == 0.0) return;
    mat3 normalMatrix = mat3(viewMatrix);
    vec4 position = vec4(
        particlesData[gl_InstanceID * dataElementsCount + 1],
        particlesData[gl_InstanceID * dataElementsCount + 2],
        particlesData[gl_InstanceID * dataElementsCount + 3],
        1.0);
    CenterPositionView = (viewMatrix * position).xyz;
    PositionView = CenterPositionView + circleVertices[gl_VertexID] * particleSize;
    //vec3 normalView = normalize(normalMatrix * vec3(0.0, 0.0, -1.0));
    // свет применяем тут
    gl_Position = projectionMatrix * vec4(PositionView, 1.0);
}
