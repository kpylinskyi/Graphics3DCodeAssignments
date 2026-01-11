//
// Created by kpylinskyi on 12/7/25.
//

#include "KdMaterial.h"

#include "mesh_loader.h"
#include "texture.h"
#include "utils.h"

namespace xe {
    GLint KdMaterial::map_Kd_location_ = -1;

    KdMaterial::KdMaterial(const glm::vec4 &Kd)
    : Kd_(Kd)
    , use_vertex_colors_(true)
    , texture_(0)
    {}

    KdMaterial::KdMaterial(const glm::vec4 &Kd, bool use_vertex_colors)
    : Kd_(Kd)
    , use_vertex_colors_(use_vertex_colors)
    , texture_(0)
    {}

    KdMaterial::KdMaterial(const glm::vec4 &Kd, bool use_vertex_colors, GLuint texture)
    : Kd_(Kd)
    , use_vertex_colors_(use_vertex_colors)
    , texture_(texture)
    {}

    void KdMaterial::set_texture(GLuint texture) {
        if (texture <= 0) {
            std::cerr << "KdMaterial::set_texture(): texture is invalid" << std::endl;
        }
        texture_ = texture;
    }

    void KdMaterial::init() {
        xe::add_mat_function("KdMaterial", KdMaterial::create_from_mtl);

        create_material_uniform_buffer(2*sizeof(glm::vec4));
        create_program_in_engine({{GL_VERTEX_SHADER, "Kd_vs.glsl"},{GL_FRAGMENT_SHADER, "Kd_fs.glsl"}});

        map_Kd_location_ = glGetUniformLocation(program(),"map_Kd");
        if (map_Kd_location_ == -1) {
            SPDLOG_WARN("Cannot find map_Kd uniform");
        }

        SPDLOG_WARN("map_Kd uniform location: {}", map_Kd_location_);
    }

    Material *KdMaterial::create_from_mtl(const mtl_material_t &mat, std::string mtl_dir) {
        glm::vec4 color = get_color(mat.diffuse);
        SPDLOG_DEBUG("Adding ColorMaterial {}", glm::to_string(color));
        SPDLOG_INFO("Diffuse texture name: '{}'", mat.diffuse_texname);
        SPDLOG_INFO("MTL directory: '{}'", mtl_dir);
        auto material = new xe::KdMaterial(color, false);
        if (!mat.diffuse_texname.empty()) {
            auto texture = xe::create_texture(mtl_dir + "/" + mat.diffuse_texname, true);
            SPDLOG_DEBUG("Adding Texture {} {:1d}", mat.diffuse_texname, texture);
            if (texture > 0) {
                material->set_texture(texture);
            }
        }

        return material;
    }

    void KdMaterial::bind() const {
        OGL_CALL(glUseProgram(program()));
        OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 0, material_uniform_buffer()));
        OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(glm::vec4), &Kd_));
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
