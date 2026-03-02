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

    // Базовый цвет с учетом текстуры (как в правильной версии)
    vec4 base_color = Kd;
    if (use_map_Kd != 0) {
        base_color *= texture(map_Kd, tex_coord);
    }

    // Ambient компонент
    vec3 final_color = Ka.rgb * ambient;

    // Вектор взгляда
    vec3 V = normalize(-vertex_position_vs);

    for (int i = 0; i < n_lights; ++i) {
        vec3 L_vec = lights[i].position - vertex_position_vs;
        float light_distance = length(L_vec);
        vec3 L = normalize(L_vec);
        
        float diffuse_factor = max(dot(normal, L), 0.0);
        
        float r = max(lights[i].radius, light_distance);
        float attenuation = 1.0 / (r * r);

        // Half-vector для specular
        vec3 H = normalize(L + V);
        float NdotH = max(dot(normal, H), 0.0);
        
        // Нормализация specular
        float normalization = (Ns + 8.0) / (8.0 * PI);
        vec3 specular = Ks.rgb * normalization * pow(NdotH, Ns);

        // Добавляем диффузную и specular компоненты вместе (как в правильной версии)
        final_color += (base_color.rgb * INV_PI + specular) 
                     * lights[i].color 
                     * lights[i].intensity 
                     * diffuse_factor 
                     * attenuation;
    }

    vFragColor.a = base_color.a;
    vFragColor.rgb = srgb_gamma_correction(final_color);
}