#version 460 core

out vec3 PositionView;
out vec3 NormalView;
out vec4 Color;
out vec2 TexCoord;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

// есть в Skidmarks.h
const int polygonsOnSkidmark = 2;
const int verticesOnPolygon = 3;
const int dataElementsOnVertex = 4;
const int skidmarkDataLength = polygonsOnSkidmark * verticesOnPolygon * dataElementsOnVertex;
layout (std430, binding = 2) readonly buffer skidmarksDataBuffer {
    float skidmarksData[];
};

void main() {
    mat4 modelViewMatrix = viewMatrix;
    mat4 modelViewProjectionMatrix = projectionMatrix * viewMatrix;
    mat3 normalMatrix = mat3(modelViewMatrix);
    int dataIndex = gl_InstanceID * skidmarkDataLength + gl_VertexID * dataElementsOnVertex;
    vec4 position = vec4(
        skidmarksData[dataIndex + 0],
        skidmarksData[dataIndex + 1],
        skidmarksData[dataIndex + 2],
        1.0);
    PositionView = vec3(modelViewMatrix * position);
    vec3 normal = vec3(0.0, 0.0, 1.0);
    NormalView = normalize(normalMatrix * normal);
    Color = vec4(1.0, 1.0, 0.0, skidmarksData[dataIndex + 3]);
    //TexCoord = in_TexCoord;
    gl_Position = modelViewProjectionMatrix * position;
}
