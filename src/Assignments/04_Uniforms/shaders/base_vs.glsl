#version 420

layout(location=0) in vec3 a_vertex_position;
layout(location=1) in vec3 a_vertex_color;

out vec3 vertex_color;

layout(std140, binding=1) uniform Transformations {
    vec2 scale;
    vec2 translation;
    mat2 rotation;
};

void main() {
    gl_Position = vec4(rotation*(scale*a_vertex_position.xy)+translation, a_vertex_position.z, 1.0f);
    vertex_color = a_vertex_color;
}