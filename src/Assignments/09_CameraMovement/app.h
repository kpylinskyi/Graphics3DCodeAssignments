//
// Created by pbialas on 05.08.2020.
//

#pragma once

#include "glad/gl.h"
#include "glm/glm.hpp"
#include "Application/application.h"

class Camera;
class CameraController;

class SimpleShapeApplication : public xe::Application {
public:
    SimpleShapeApplication(int width, int height, std::string title, bool debug, int swap_interval = 1)
    : Application(width, height, title,debug, swap_interval)
    , vao_(0)
    , u_trans_buffer_handle_(0)
    , camera_(nullptr)
    , controller_(nullptr)
    , M_()
    {}

    void framebuffer_resize_callback(int w, int h) override;
    void scroll_callback(double x_offset, double y_offset) override;
    void mouse_button_callback(int button, int action, int mods) override;
    void cursor_position_callback(double x, double y) override;

    void init() override;

    void frame() override;

    void set_camera(Camera *camera) { camera_ = camera; }
    void set_controller(CameraController *controller) { controller_ = controller; }

    Camera* camera() const;

private:
    GLuint vao_;
    GLuint u_trans_buffer_handle_;

    Camera* camera_;
    CameraController *controller_;

    glm::mat4 M_;
};
