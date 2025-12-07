#version 420

layout(location=0) out vec4 vFragColor;
in vec4 vertex_color;

layout(std140, binding=0) uniform KdMaterial {
    vec4 Kd;
    bool use_vertex_color;
};

void main() {
    vFragColor = use_vertex_color ? vertex_color * Kd : Kd;
}
