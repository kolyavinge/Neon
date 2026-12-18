#version 460 core

out vec4 FragColor;

in float Lifetime;

void main() {
    FragColor = vec4(vec3(0.8), Lifetime);
}
