#version 330 core

out vec4 color;
in float out_color;

void main() {
    color = vec4(out_color, 0.3f, 0.3f, 1.0f);
}