#version 330 core

out vec4 frag_color;

in vec3 v_color;
in vec2 v_tex_coord;

uniform sampler2D u_texture1;
uniform sampler2D u_texture2;
uniform float u_mix_value;

void main() {
    vec2 happyface = vec2(1.0f - v_tex_coord.x, v_tex_coord.y);

    //frag_color = mix(texture(u_texture1, v_tex_coord), texture(u_texture2, happyface), 1.0) * vec4(v_color, 1.0f);
    frag_color = mix(texture(u_texture1, v_tex_coord), texture(u_texture2, happyface), u_mix_value);
}