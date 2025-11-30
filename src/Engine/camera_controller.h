//
// Created by kpylinskyi on 11/9/25.
//

#ifndef GRAPHICS3DCODE_CAMERA_CONTROLLER_H
#define GRAPHICS3DCODE_CAMERA_CONTROLLER_H

namespace xe {
    class Camera;

    class CameraController {
    public:
        CameraController();
        explicit CameraController(Camera* camera);

        void set_camera(Camera *camera);

        void rotate_camera(float dx, float dy);

        void mouse_moved(float x, float y);

        void LMB_pressed(float x, float y);
        void LMB_released(float x, float y);
    private:
        Camera *camera_;
        float scale_;

        bool LMB_pressed_;
        float x_;
        float y_;
    };
}

#endif //GRAPHICS3DCODE_CAMERA_CONTROLLER_H