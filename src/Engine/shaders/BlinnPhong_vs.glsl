#version 420

layout(location=0) in vec3 a_vertex_position;
layout(location=1) in vec3 a_vertex_normal;
layout(location=5) in vec3 a_vertex_color_0;
layout(location=3) in vec2 a_vertex_texcoord_0;

layout(std140, binding=1) uniform Transformations {
    mat4 PVM;
    mat4 VM;
    mat3 VM_Normal;
};

out vec3 vertex_normal_vs;
out vec3 vertex_position_vs;
out vec4 vertex_color;
out vec2 vertex_texcoord_0;

void main() {
    gl_Position = PVM * vec4(a_vertex_position, 1.0f);
    vertex_normal_vs = normalize(VM_Normal * a_vertex_normal);
    vec4 a_vertex_position_vs = VM * vec4(a_vertex_position, 1.0f);
    vertex_position_vs = a_vertex_position_vs.xyz/a_vertex_position_vs.w;
    vertex_color = vec4(a_vertex_color_0, 1.0f);
    vertex_texcoord_0 = a_vertex_texcoord_0;
}