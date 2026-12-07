#version 330 core

out vec4 frag_color;

in vec3 v_color;
in vec2 v_tex_coord;

uniform sampler2D u_texture1;
uniform sampler2D u_texture2;

void main() {
    frag_color = mix(texture(u_texture1, v_tex_coord), texture(u_texture2, v_tex_coord), 0.2) * vec4(v_color, 1.0f);
}