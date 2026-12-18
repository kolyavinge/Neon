#version 460 core

out vec4 FragColor;

in vec3 PositionView;
in vec3 NormalView;
in float Lifetime;

uniform bool isLightEnabled;

void main() {
    FragColor = vec4(vec3(1.0), Lifetime);
}
