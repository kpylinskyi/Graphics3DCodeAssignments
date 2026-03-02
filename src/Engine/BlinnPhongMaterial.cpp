//
// Created by kpylinskyi on 12/7/25.
//

#include "BlinnPhongMaterial.h"

#include "mesh_loader.h"
#include "texture.h"
#include "utils.h"

namespace xe {
    GLint BlinnPhongMaterial::map_Kd_location_ = -1;

    BlinnPhongMaterial::BlinnPhongMaterial(const glm::vec4 &Kd)
    : Kd_(Kd)
    , Ka_(glm::vec4())
    , Ks_(glm::vec4(1.0f))
    , Ns_(500.0f)
    , use_vertex_colors_(true)
    , texture_(0)
    {}

    BlinnPhongMaterial::BlinnPhongMaterial(const glm::vec4 &Kd, const glm::vec4 &Ka, bool use_vertex_colors)
    : Kd_(Kd)
    , Ka_(Ka)
    , Ks_(glm::vec4(1.0f))
    , Ns_(500.0f)
    , use_vertex_colors_(use_vertex_colors)
    , texture_(0)
    {}

    BlinnPhongMaterial::BlinnPhongMaterial(const glm::vec4 &Kd, const glm::vec4 &Ka, bool use_vertex_colors, GLuint texture)
    : Kd_(Kd)
    , Ka_(Ka)
    , Ks_(glm::vec4(1.0f))
    , Ns_(500.0f)
    , use_vertex_colors_(use_vertex_colors)
    , texture_(texture)
    {}

    void BlinnPhongMaterial::set_texture(GLuint texture) {
        if (texture <= 0) {
            std::cerr << "BlinnPhongMaterial::set_texture(): texture is invalid" << std::endl;
        }
        texture_ = texture;
    }

    void BlinnPhongMaterial::init() {
        create_material_uniform_buffer(5 * sizeof(glm::vec4));
        create_program_in_engine({{GL_VERTEX_SHADER, "BlinnPhong_vs.glsl"},{GL_FRAGMENT_SHADER, "BlinnPhong_fs.glsl"}});

        map_Kd_location_ = glGetUniformLocation(program(),"map_Kd");
        if (map_Kd_location_ == -1) {
            SPDLOG_WARN("Cannot find map_Kd uniform");
        }

        SPDLOG_WARN("map_Kd uniform location: {}", map_Kd_location_);
        xe::add_mat_function("BlinnPhongMaterial", BlinnPhongMaterial::create_from_mtl);
    }

    Material *BlinnPhongMaterial::create_from_mtl(const mtl_material_t &mat, std::string mtl_dir) {
        glm::vec4 color = xe::get_color(mat.diffuse);
        SPDLOG_DEBUG("Adding colorMaterial", glm::to_string(color));
        
        glm::vec4 ambient = get_color(mat.ambient);
        SPDLOG_DEBUG("Adding AmbientMaterial", glm::to_string(ambient));

        glm::vec4 specular = get_color(mat.specular);
        float shininess = mat.shininess;
        SPDLOG_DEBUG("Adding Specular: {}, Shininess: {}", glm::to_string(specular), shininess);

        const auto material = new xe::BlinnPhongMaterial(color, ambient, false);

        material->Ks_ = specular;
        material->Ns_ = shininess;

        if (!mat.diffuse_texname.empty()) {
            auto texture = xe::create_texture(mtl_dir + "/" + mat.diffuse_texname, true);
            SPDLOG_DEBUG("Adding Texture {} {:1d}", mat.diffuse_texname, texture);
            if (texture > 0) {
                material->set_texture(texture);
            }
        }

        return material;
    }

    void BlinnPhongMaterial::bind() const {
        OGL_CALL(glUseProgram(program()));
        OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 0, material_uniform_buffer()));

        OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(glm::vec4), &Ka_));
        OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, sizeof(glm::vec4), sizeof(glm::vec4), &Kd_));
        
        OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, 2*sizeof(glm::vec4), sizeof(glm::vec4), &Ks_));
        OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, 3*sizeof(glm::vec4), sizeof(float), &Ns_));
        
        OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, 3*sizeof(glm::vec4) + sizeof(float), sizeof(int), &use_vertex_colors_));

        if (texture_ > 0) {

            GLuint use_map_Kd = 1;

            OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, 3*sizeof(glm::vec4) + sizeof(float) + sizeof(int), sizeof(int), &use_map_Kd));

            OGL_CALL(glActiveTexture(GL_TEXTURE0));
            OGL_CALL(glBindTexture(GL_TEXTURE_2D, texture_));

            // Set the sampler uniform to texture unit 0
            if (map_Kd_location_ != -1) {
                OGL_CALL(glUniform1i(map_Kd_location_, 0));
            }
        } else {
            // Load 0 into use_map_Kd field
            GLuint use_map_Kd = 0;
            OGL_CALL(glBufferSubData(GL_UNIFORM_BUFFER, 3*sizeof(glm::vec4) + sizeof(float) + sizeof(int), sizeof(int), &use_map_Kd));
    }
    }

    void BlinnPhongMaterial::unbind() const {
        // Unbind texture if it was bound
        if (texture_ > 0) {
            OGL_CALL(glActiveTexture(GL_TEXTURE0));
            OGL_CALL(glBindTexture(GL_TEXTURE_2D, 0));
        }

        OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 0, 0));
        OGL_CALL(glUseProgram(0));

        AbstractMaterial<BlinnPhongMaterial>::unbind();
    }
}
