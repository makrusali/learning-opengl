#version 330 core

layout (location = 0) in vec3 in_pos;

out float out_color;

uniform float in_color;

void main() {
    gl_Position = vec4(in_pos.xyz, 1.0f);
    out_color = in_color;
}