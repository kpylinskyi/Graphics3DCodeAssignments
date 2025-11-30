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

#include "Engine/Mesh.h"
#include "Engine/camera.h"
#include "Engine/camera_controller.h"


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

    auto program = xe::utils::create_program(
            {
                    {GL_VERTEX_SHADER,   std::string(PROJECT_DIR) + "/shaders/base_vs.glsl"},
                    {GL_FRAGMENT_SHADER, std::string(PROJECT_DIR) + "/shaders/base_fs.glsl"}
            });


    if (!program) {
        SPDLOG_CRITICAL("Invalid program");
        exit(-1);
    }

    auto [w, h] = frame_buffer_size();

    set_camera(new xe::Camera);

    camera()->perspective(
        glm::radians(45.0f),
        static_cast<float>(w) / static_cast<float>(h),
        0.1f,
        20.0f
        );

    camera()->look_at(
        glm::vec3(2.0f, 1.0f, 2.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
        );

    set_controller(new xe::CameraController(camera()));

    M_ = 1.0f;

    // A vector containing the x,y,z vertex coordinates and RGB colors for each vertex
    std::vector<GLfloat> vertices = {
        //Base
        -0.5f, 0.5f, 0.0f,  0.5f, 0.5f, 0.5f,
        -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 0.5f,
        0.5f, -0.5f, 0.0f,  0.5f, 0.5f, 0.5f,

        0.5, 0.5, 0.0f,     0.5f,0.5f,0.5f,

        //+x facing side
        0.5f, 0.5f, 0.0f,   1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
        
        //-x facing side
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f,  0.0f, 1.0f, 0.0f,

        //+y facing side
        -0.5f, 0.5f, 0.0f,  0.0f, 0.0f, 1.0f,
        0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, 0.0f,   0.0f, 0.0f, 1.0f, 

        //-y facing side
        -0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f,   1.0f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 0.0f
    };

    std::vector<GLubyte> indices={
        2, 1, 0,
        0, 3, 2, 
        4, 5, 6, 
        7, 8, 9,
        10, 11, 12,
        15, 14, 13
    };

    const auto pyramid = new xe::Mesh(6 * sizeof(float), vertices.size() * sizeof(float), GL_STATIC_DRAW,
                             indices.size() * sizeof(GLubyte), GL_UNSIGNED_BYTE, GL_STATIC_DRAW);

    pyramid->load_vertices(0, vertices.size() * sizeof(GLfloat), vertices.data());
    pyramid->add_attribute(xe::AttributeType::POSITION, 3, GL_FLOAT, 0);
    pyramid->add_attribute(xe::AttributeType::COLOR_0, 3, GL_FLOAT, 3 * sizeof(float));
    pyramid->load_indices(0, indices.size() * sizeof(GLubyte), indices.data());

    pyramid->add_submesh(0, indices.size());

    add_mesh(pyramid);

    //Uniform buffer 
    OGL_CALL(glCreateBuffers(1, &u_trans_buffer_handle_));
    OGL_CALL(glNamedBufferData(u_trans_buffer_handle_, 16*sizeof(float), nullptr, GL_DYNAMIC_DRAW));

    OGL_CALL(glClearColor(0.81f, 0.81f, 0.8f, 1.0f));

    OGL_CALL(glViewport(0, 0, w, h));

    OGL_CALL(glUseProgram(program));

    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
}

void SimpleShapeApplication::frame() {
    glm::mat4 PVM= camera()->projection() * camera()->view() * M_;
    OGL_CALL(glNamedBufferSubData(u_trans_buffer_handle_, 0*sizeof(float),16*sizeof(float), &PVM[0]));
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 1, u_trans_buffer_handle_));

    for (const auto mesh: meshes_) {
        mesh->draw();
    }

    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 1, 0));
}

xe::Camera* SimpleShapeApplication::camera() const {
    assert(camera_);
    return camera_;
}

void SimpleShapeApplication::add_mesh(xe::Mesh *mesh) {
    meshes_.push_back(mesh);
}