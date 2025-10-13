//
// Created by pbialas on 05.08.2020.
//

#pragma once

#include <vector>

#include "glad/gl.h"

#include "Application/application.h"


class SimpleShapeApplication : public xe::Application {
public:
    SimpleShapeApplication(int width, int height, std::string title, bool debug, int swap_interval = 1)
    : Application(width, height, title, debug, swap_interval)
    , vao_(0)
    , u_mixer_(0)
    , u_pvm_(0)
    {}

    void init() override;

    void frame() override;

private:
    GLuint vao_;

    // Uniforms handles
    GLuint u_mixer_;
    GLuint u_pvm_;
};