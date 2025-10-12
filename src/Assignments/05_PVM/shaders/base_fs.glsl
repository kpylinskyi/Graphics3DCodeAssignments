#version 420

layout(location=0) out vec4 vFragColor;

in vec3 vertex_color;

layout(std140, binding = 0) uniform Mixer {
    float strength;
    vec3  mix_color;
};

void main() {
    vec3 final_color = mix(vertex_color, mix_color, strength);
    vFragColor = vec4(final_color, 1.0f);
}
