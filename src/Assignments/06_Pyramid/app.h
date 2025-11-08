//
// Created by pbialas on 05.08.2020.
//

#pragma once

#include "pvm_state.h"
#include "glad/gl.h"

#include "Application/application.h"


class SimpleShapeApplication : public xe::Application {
public:
    SimpleShapeApplication(int width, int height, std::string title, bool debug, int swap_interval = 1)
    : Application(width, height, title, debug, swap_interval)
    , vao_(0)
    , u_mixer_(0)
    , u_pvm_(0)
    , camera_state_{}
    , model_state_{}
    {}

    void init() override;

    void frame() override;

private:
    GLuint vao_;

    // Uniforms handles
    GLuint u_mixer_;
    GLuint u_pvm_;

    // Navigation state
    CameraState camera_state_;
    ModelState model_state_;

    /**
     * @brief Handles keyboard input for camera and model navigation controls.
     *
     * This method processes keyboard input to modify the camera position, orientation,
     * and projection settings, as well as the model's transformation (position, rotation, scale).
     * It should be called once per frame to continuously update the navigation state.
     *
     * @details
     * The method modifies the following member variables:
     * - camera_state_: Camera position, orientation, and projection parameters
     * - model_state_: Model transformation parameters (position, rotation, scale)
     *
     * **Camera Controls:**
     * - TAB: Increase camera distance from origin (zoom out)
     * - E: Decrease camera distance from origin (zoom in, minimum 0.0001)
     * - A: Rotate camera counter-clockwise around the model
     * - D: Rotate camera clockwise around the model
     * - W: Move camera upward (increase height)
     * - S: Move camera downward (decrease height)
     * - Z: Increase field of view (zoom out lens, max 120°)
     * - X: Decrease field of view (zoom in lens, min 30°)
     *
     * **Model Controls:**
     * - J: Rotate model counter-clockwise around Z-axis
     * - L: Rotate model clockwise around Z-axis
     * - I: Increase model scale
     * - K: Decrease model scale (minimum 0.1)
     * - Arrow Up: Move model forward (+Y direction)
     * - Arrow Down: Move model backward (-Y direction)
     * - Arrow Left: Move model left (-X direction)
     * - Arrow Right: Move model right (+X direction)
     *
     * **Utility Controls:**
     * - R: Reset all camera and model parameters to default values
     * - P: Print current camera and model state to console
     *
     * @note All transformations are applied smoothly and continuously while the key is held.
     * @note Camera orbits around the origin while always looking at (0, 0, 0).
     * @note The camera uses a Z-up coordinate system.
     *
     * @see CameraState
     * @see ModelState
     * @see log_pvm_state()
     */
    void handle_navigation();
};