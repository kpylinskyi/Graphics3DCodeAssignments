//
// Created by kpylinskyi on 12/7/25.
//

#include "KdMaterial.h"

namespace xe {
    GLint KdMaterial::map_Kd_location_ = -1;

    // Original constructor - sets texture to zero
    KdMaterial::KdMaterial(const glm::vec4 &Kd, bool use_vertex_colors)
    : Kd_(Kd)
    , use_vertex_colors_(use_vertex_colors)
    , texture_(0)
    {}

    // New three parameter constructor
    KdMaterial::KdMaterial(const glm::vec4 &Kd, bool use_vertex_colors, GLuint texture)
    : Kd_(Kd)
    , use_vertex_colors_(use_vertex_colors)
    , texture_(texture)
    {}

    void KdMaterial::init() {
        create_material_uniform_buffer(2*sizeof(glm::vec4));
        create_program_in_engine({{GL_VERTEX_SHADER, "Kd_vs.glsl"},{GL_FRAGMENT_SHADER, "Kd_fs.glsl"}});

        map_Kd_location_ = glGetUniformLocation(program(),"map_Kd");
        if (map_Kd_location_ == -1) {
            SPDLOG_WARN("Cannot find map_Kd uniform");
        }

        SPDLOG_WARN("map_Kd uniform location: {}", map_Kd_location_);
    }

    void KdMaterial::bind() const {
        OGL_CALL(glUseProgram(program()));
        OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 0, material_uniform_buffer()));
        OGL_CALL(glNamedBufferSubData(material_uniform_buffer(), 0, sizeof(glm::vec4), &Kd_));
        OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, sizeof(glm::vec4), sizeof(int), &use_vertex_colors_));

        // Check if texture is available
        if (texture_ > 0) {
            // Load 1 into use_map_Kd field
            GLuint use_map_Kd = 1;
            OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, sizeof(glm::vec4) + sizeof(int), sizeof(int), &use_map_Kd));

            // Set active texture unit to 0 and bind texture
            OGL_CALL(glActiveTexture(GL_TEXTURE0));
            OGL_CALL(glBindTexture(GL_TEXTURE_2D, texture_));

            // Set the sampler uniform to texture unit 0
            if (map_Kd_location_ != -1) {
                OGL_CALL(glUniform1i(map_Kd_location_, 0));
            }
        } else {
            // Load 0 into use_map_Kd field
            GLuint use_map_Kd = 0;
            OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, sizeof(glm::vec4) + sizeof(int), sizeof(int), &use_map_Kd));
        }
    }

    void KdMaterial::unbind() const {
        // Unbind texture if it was bound
        if (texture_ > 0) {
            OGL_CALL(glActiveTexture(GL_TEXTURE0));
            OGL_CALL(glBindTexture(GL_TEXTURE_2D, 0));
        }

        OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 0, 0));
        OGL_CALL(glUseProgram(0));

        AbstractMaterial<KdMaterial>::unbind();
    }
}
