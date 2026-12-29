#version 460 core

out vec3 PositionView;
out vec3 NormalView;
out vec4 Color;
out vec2 TexCoord;
out float TexAlpha;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

// есть в Skidmarks.h
const int polygonsOnSkidmark = 2;
const int verticesOnPolygon = 3;
const int dataElementsOnVertex = 4;
const int dataElementsBeforeFirstVertex = 3;
const int skidmarkDataLength = dataElementsBeforeFirstVertex + polygonsOnSkidmark * verticesOnPolygon * dataElementsOnVertex;

layout (std430, binding = 2) readonly buffer skidmarksDataBuffer {
    float skidmarksData[];
};

const vec2 texCoords[] = vec2[6]
(
    vec2(0.0, 0.0),
    vec2(1.0, 0.0),
    vec2(1.0, 1.0),
    vec2(0.0, 0.0),
    vec2(1.0, 1.0),
    vec2(1.0, 0.0)
);

void main() {
    mat4 modelViewMatrix = viewMatrix;
    mat4 modelViewProjectionMatrix = projectionMatrix * viewMatrix;
    mat3 normalMatrix = mat3(modelViewMatrix);
    int normalIndex = gl_InstanceID * skidmarkDataLength;
    vec3 normal = vec3(
        skidmarksData[normalIndex + 0],
        skidmarksData[normalIndex + 1],
        skidmarksData[normalIndex + 2]);
    int dataIndex = gl_InstanceID * skidmarkDataLength + dataElementsBeforeFirstVertex + gl_VertexID * dataElementsOnVertex;
    vec4 position = vec4(
        skidmarksData[dataIndex + 0],
        skidmarksData[dataIndex + 1],
        skidmarksData[dataIndex + 2],
        1.0);
    PositionView = vec3(modelViewMatrix * position);
    NormalView = normalize(normalMatrix * normal);
    TexCoord = texCoords[gl_VertexID];
    TexAlpha = skidmarksData[dataIndex + 3];
    gl_Position = modelViewProjectionMatrix * position;
}
