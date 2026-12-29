#version 460 core

layout (location = 0) in vec3 in_Position;
layout (location = 1) in vec3 in_Normal;
layout (location = 2) in vec4 in_Color;
layout (location = 3) in vec2 in_TexCoord;

out vec3 PositionView;
out vec3 NormalView;
out vec4 Color;
out vec2 TexCoord;
out float TexAlpha;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

uniform bool enableInstances;
layout (std430, binding = 0) readonly buffer modelMatricesBuffer {
    mat4 modelMatrices[];
};

void main() {
    mat4 model = enableInstances ? modelMatrices[gl_InstanceID] : modelMatrix;
    mat4 modelViewMatrix = viewMatrix * model;
    mat4 modelViewProjectionMatrix = projectionMatrix * viewMatrix * model;
    mat3 normalMatrix = mat3(modelViewMatrix);
    PositionView = vec3(modelViewMatrix * vec4(in_Position, 1.0));
    NormalView = normalize(normalMatrix * in_Normal);
    Color = in_Color;
    TexCoord = in_TexCoord;
    TexAlpha = 1.0;
    gl_Position = modelViewProjectionMatrix * vec4(in_Position, 1.0);
}
