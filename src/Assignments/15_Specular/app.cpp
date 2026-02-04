//
// Created by pbialas on 25.09.2020.
//


#include "app.h"
#include <vector>
#include "spdlog/spdlog.h"
#include "glad/gl.h"
#include "Application/utils.h"
#include "glm/glm.hpp"
#include <glm/gtc/type_ptr.hpp>

#include "Engine/BlinnPhongMaterial.h"
#include "stb/stb_image.h"
#include "Engine/Mesh.h"
#include "Engine/camera.h"
#include "Engine/camera_controller.h"
#include "Engine/KdMaterial.h"
#include "Engine/mesh_loader.h"
#include "Engine/texture.h"


void SimpleShapeApplication::framebuffer_resize_callback(int w, int h) {
    camera()->set_aspect( static_cast<float>(w) / static_cast<float>(h));
    OGL_CALL(glViewport(0, 0, w, h));
}

void SimpleShapeApplication::scroll_callback(double x_offset, double y_offset) {
    Application::scroll_callback(x_offset, y_offset);
    camera()->zoom(static_cast<float>(y_offset / 20.0f));
}

void SimpleShapeApplication::mouse_button_callback(int button, int action, int mods) {
    Application::mouse_button_callback(button, action, mods);

    if (controller_) {
        double x, y;
        glfwGetCursorPos(window_, &x, &y);

        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
            controller_->LMB_pressed(x, y);

        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
            controller_->LMB_released(x, y);
    }
}

void SimpleShapeApplication::cursor_position_callback(double x, double y) {
    Application::cursor_position_callback(x, y);
    if (controller_) {
        controller_->mouse_moved(x, y);
    }
}

void SimpleShapeApplication::init() {
    auto [w, h] = frame_buffer_size();

    xe::BlinnPhongMaterial::init();

    auto square = xe::load_mesh_from_obj(std::string(ROOT_DIR) + "/Models/square_specular.obj",
                                          std::string(ROOT_DIR) + "/Models");
                                          
    add_mesh(square);

    xe::PointLight white_light(glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f), 1.0f, 0.1f);
    add_light(white_light);

    set_camera(new xe::Camera);
    set_controller(new xe::CameraController(camera()));

    camera()->perspective(
        glm::radians(45.0f),
        static_cast<float>(w) / static_cast<float>(h),
        0.1f,
        20.0f
        );

    camera()->look_at(
        glm::vec3(0.0f, 0.0f, 3.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
        );

    M_ = 1.0f;

    OGL_CALL(glCreateBuffers(1, &u_trans_buffer_handle_));
    OGL_CALL(glNamedBufferData(u_trans_buffer_handle_, 48*sizeof(float), NULL, GL_DYNAMIC_DRAW));

    // Lights
    OGL_CALL(glCreateBuffers(1, &u_light_buffer_handle_));
    OGL_CALL(glNamedBufferData(
        u_light_buffer_handle_,
        (sizeof(glm::vec3)+sizeof(int)+16*sizeof(xe::PointLight)),
        nullptr,
        GL_DYNAMIC_DRAW  
    ));

    OGL_CALL(glClearColor(0.81f, 0.81f, 0.8f, 1.0f));

    OGL_CALL(glViewport(0, 0, w, h));

    // glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
}

void SimpleShapeApplication::frame() {
    glm::mat4 PVM = camera()->projection() * camera()->view() * M_;
    glm::mat4 VM = camera()->view() * M_;

    // Calculate VM_Normal
    auto R = glm::mat3(VM);
    auto VM_Normal = glm::mat3(
        glm::cross(R[1], R[2]),
        glm::cross(R[2], R[0]),
        glm::cross(R[0], R[1])
    );

    constexpr glm::vec3 ambient = {0.25f, 0.25f, 0.25f};

    OGL_CALL(glNamedBufferSubData(u_light_buffer_handle_, 0*sizeof(float), sizeof(glm::vec3), &ambient[0]));

    int n_lights=lights_.size();
    OGL_CALL(glNamedBufferSubData(u_light_buffer_handle_, sizeof(glm::vec3), sizeof(int), &n_lights));

    for(int i=0; i<n_lights; ++i){
        xe::PointLight transformed_light = xe::transform(lights_[i], VM);
        size_t light_offset = sizeof(glm::vec3) + sizeof(int) + i*sizeof(xe::PointLight);
        OGL_CALL(glNamedBufferSubData(u_light_buffer_handle_, light_offset, sizeof(xe::PointLight), &transformed_light)); 
    }
    
    OGL_CALL(glNamedBufferSubData(u_trans_buffer_handle_, 0*sizeof(float), 16*sizeof(float), &PVM[0]));
    OGL_CALL(glNamedBufferSubData(u_trans_buffer_handle_, 16*sizeof(float), 16*sizeof(float), &VM[0]));
    OGL_CALL(glNamedBufferSubData(u_trans_buffer_handle_, 32*sizeof(float) +0*sizeof(glm::vec4), sizeof(glm::vec3), &VM_Normal[0]));
    OGL_CALL(glNamedBufferSubData(u_trans_buffer_handle_, 32*sizeof(float)+ 1*sizeof(glm::vec4), sizeof(glm::vec3), &VM_Normal[1]));
    OGL_CALL(glNamedBufferSubData(u_trans_buffer_handle_, 32*sizeof(float)+ 2*sizeof(glm::vec4), sizeof(glm::vec3), &VM_Normal[2]));

    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 1, u_trans_buffer_handle_));
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 2, u_light_buffer_handle_));


    for (const auto mesh: meshes_) {
        mesh->draw();
    }

    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 1, 0));
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 2, 0));
}

xe::Camera* SimpleShapeApplication::camera() const {
    assert(camera_);
    return camera_;
}

void SimpleShapeApplication::add_mesh(xe::Mesh *mesh) {
    meshes_.push_back(mesh);
}

void SimpleShapeApplication::add_light(xe::PointLight light) {
    lights_.push_back(light);
}