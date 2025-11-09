//
// Created by pbialas on 05.08.2020.
//

#pragma once

#include "camera.h"
#include "glad/gl.h"
#include "glm/glm.hpp"
#include "Application/application.h"


class SimpleShapeApplication : public xe::Application {
public:
    SimpleShapeApplication(int width, int height, std::string title, bool debug, int swap_interval = 1) : Application(
            width, height, title,
            debug, swap_interval), camera_(nullptr)  {}

    void init() override;

    void frame() override;

    void framebuffer_resize_callback(int w, int h) override;
    void scroll_callback(double x_offset, double y_offset) override;

    void set_camera(Camera *camera) { camera_ = camera; }

    Camera* camera() const;

private:
    GLuint vao_;
    GLuint u_trans_buffer_handle_;

    Camera* camera_;
   
    glm::mat4 P_;
    glm::mat4 M_;
};