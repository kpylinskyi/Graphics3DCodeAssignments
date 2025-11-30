//
// Created by kpylinskyi on 11/9/25.
//

#include "Engine/camera.h"
#include "Engine/camera_controller.h"

namespace xe {
    CameraController::CameraController()
    : camera_(nullptr)
    , scale_(20.0f)
    , LMB_pressed_(false)
    {}

    CameraController::CameraController(Camera *camera)
    : camera_(camera)
    , scale_(0.01f)
    , LMB_pressed_(false)
    {}

    void CameraController::set_camera(Camera *camera) {
        camera_ = camera;
    }

    void CameraController::rotate_camera(float dx, float dy) {
        camera_->rotate_around_center(-scale_ * dy, camera_->x());
        camera_->rotate_around_center(-scale_ * dx, camera_->y());
    }

    void CameraController::mouse_moved(float x, float y) {
        if (LMB_pressed_) {
            auto dx = x - x_;
            auto dy = y - y_;
            x_ = x;
            y_ = y;

            rotate_camera(dx, dy);
        }
    }

    void CameraController::LMB_pressed(float x, float y) {
        LMB_pressed_ = true;
        x_ = x;
        y_ = y;
    }

    void CameraController::LMB_released(float x, float y) {
        LMB_pressed_ = false;
        auto dx = x - x_;
        auto dy = y - y_;

        rotate_camera(dx, dy);
    };
}