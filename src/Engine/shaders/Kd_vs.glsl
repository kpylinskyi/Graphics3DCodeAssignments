#version 420

layout(location=0) in  vec3 a_vertex_position;
layout (location=5) in vec3 a_vertex_color;

layout(std140, binding=1) uniform Transformations {
       mat4 PVM;
};

out vec4 vertex_color;

void main() {
    gl_Position = PVM * vec4(a_vertex_position, 1.0);
    vertex_color = vec4(a_vertex_color, 1.0f);
}
