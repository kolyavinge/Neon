#version 460 core

layout (location = 0) in vec3 in_Position;

out vec3 PositionView;
out vec3 NormalView;
out float Lifetime;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

layout (std430, binding = 1) readonly buffer lifetimesBuffer {
    float lifetimes[];
};

layout (std430, binding = 2) readonly buffer positionsBuffer {
    vec3 positions[];
};

void main() {
    vec3 p = positions[gl_InstanceID];
    mat4 translate = mat4(1.0, 0.0, 0.0, 0.0,
                          0.0, 1.0, 0.0, 0.0,
                          0.0, 0.0, 1.0, 0.0,
                          p.x, p.y, p.z, 1.0);
    float s = 0.02;
    mat4 scale = mat4(  s, 0.0, 0.0, 0.0,
                      0.0,   s, 0.0, 0.0,
                      0.0, 0.0,   s, 0.0,
                      0.0, 0.0, 0.0, 1.0);
    mat4 model = translate * scale;
    mat4 modelViewMatrix = viewMatrix * model;
    mat4 modelViewProjectionMatrix = projectionMatrix * viewMatrix * model;
    mat3 normalMatrix = mat3(modelViewMatrix);
    PositionView = vec3(modelViewMatrix * vec4(in_Position, 1.0));
    NormalView = normalize(normalMatrix * vec3(0.0, 0.0, -1.0));
    Lifetime = lifetimes[gl_InstanceID];
    gl_Position = modelViewProjectionMatrix * vec4(in_Position, 1.0);
}
