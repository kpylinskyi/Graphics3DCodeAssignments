#version 410

layout(location=0) in vec3 a_vertex_position;   // read vertex position.
layout(location=1) in vec3 a_vertex_color;      // read vertex color.

out vec3 vertex_color; // pass color to fragment shader.

void main() {
    gl_Position = vec4(a_vertex_position, 1.0f);
    vertex_color = a_vertex_color;
}
