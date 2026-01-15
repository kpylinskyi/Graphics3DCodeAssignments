#version 420

layout(location=0) out vec4 vFragColor;
in vec3 vertex_normal_vs;
in vec3 vertex_position_vs;
in vec4 vertex_color;
in vec2 vertex_texcoord_0;

layout(std140, binding=0) uniform Material {
    vec4 Kd;
    vec4 Ka;
    bool use_vertex_color;
    bool use_map_Kd;
};

const int MAX_POINT_LIGHTS = 16;

struct PointLight {
    vec3 position;
    float radius;
    vec3 color;
    float intensity;
};

layout (std140, binding = 2) uniform Lights {
    vec3 ambient;
};

uniform sampler2D map_Kd;

vec3 srgb_gamma_correction(vec3 color) {
    color = clamp(color, 0.0, 1.0);
    color = mix(color * 12.92, (1.055 * pow(color, vec3(1.0 / 2.4))) - 0.055, step(0.0031308, color));
    return color;
}

void main() {
    vec3 normal = normalize(vertex_normal_vs);

    vec4 texture_color = texture(map_Kd, vertex_texcoord_0);
    vec4 kd_color = use_vertex_color ? vertex_color * Kd : Kd;
    vec4 color = use_map_Kd ? kd_color * texture_color : kd_color;

    // Ambient lighting
    vec3 ambient_color = Ka.rgb * ambient;

    vFragColor.a = 1.0;
    vFragColor.rgb = ambient_color; // srgb_gamma_correction(ambient_color);
}