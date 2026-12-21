#version 460 core

out vec4 FragColor;

in float Lifetime;
in vec3 CenterPositionView;
in vec3 PositionView;

uniform float particleSize;

void main() {
    // м€гкие кра€ частицы
    float centerDist = clamp(length(PositionView - CenterPositionView) / particleSize, 0.0, 1.0);
    float alpha = (1.0 - centerDist) * Lifetime;
    FragColor = vec4(vec3(0.1), alpha);
}
