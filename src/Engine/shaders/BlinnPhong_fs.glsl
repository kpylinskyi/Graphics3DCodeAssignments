#version 420

layout(location=0) out vec4 vFragColor;
in vec3 vertex_normal_vs;
in vec3 vertex_position_vs;
in vec3 vertex_color;
in vec2 tex_coord;

layout(std140, binding=0) uniform Material {
    vec4 Ka;
    vec4 Kd;
    vec4 Ks;
    float Ns;
    int use_vertex_color;
    int use_map_Kd;
    ivec2 _padding; 
};

const int MAX_POINT_LIGHTS = 16;
const float PI = 3.141592653589793;
const float INV_PI = 1.0 / PI;

struct PointLight {
    vec3 position;
    float radius;
    vec3 color;
    float intensity;
};

layout (std140, binding = 2) uniform Lights {
    vec3 ambient;
    int n_lights;
    PointLight lights[MAX_POINT_LIGHTS];    
};

uniform sampler2D map_Kd;

vec3 srgb_gamma_correction(vec3 color) {
    color = clamp(color, 0.0, 1.0);
    color = mix(color * 12.92, (1.055 * pow(color, vec3(1.0 / 2.4))) - 0.055, step(0.0031308, color));
    return color;
}

void main() {
    vec3 normal = normalize(vertex_normal_vs);
    if (!gl_FrontFacing) {
        normal = -normal;
    }

    vec3 ambient_light = Ka.rgb * ambient;

    vFragColor = vec4(ambient_light, 1.0f);

    vec3 V = normalize(-vertex_position_vs);

    for (int i = 0; i < n_lights; ++i) {
        vec3 light_direction = normalize(lights[i].position - vertex_position_vs);
        float light_distance = length(lights[i].position - vertex_position_vs);
        float r = max(lights[i].radius, light_distance);
        float attenuation = 1.0 / (r * r);
        
        float diffuse = max(0.0, dot(normal, light_direction));
        vFragColor.rgb += INV_PI * Kd.rgb * lights[i].color * lights[i].intensity * attenuation * diffuse;

        vec3 H = normalize(light_direction + V);

        float NdotH = max(0.0, dot(normal, H));
        float specular_factor = (Ns + 8.0) / (8.0 * PI) * pow(NdotH, Ns);
        vec3 specular_component = specular_factor * Ks.rgb * lights[i].color * lights[i].intensity * attenuation;
        
        vFragColor.rgb += specular_component;
    }
}