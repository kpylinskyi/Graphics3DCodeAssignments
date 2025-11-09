//
// Created by kpylinskyi on 11/9/25.
//

#ifndef GRAPHICS3DCODE_CAMERA_H
#define GRAPHICS3DCODE_CAMERA_H

#include <cmath>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

namespace  {
    float logistic(float y) {
        return 1.0f/(1.0f+std::exp(-y));
    }

    float logit(float x) {
        return std::log(x/(1.0f-x));
    }
}

class Camera {
public:
    Camera() : fov_(0), aspect_(0), near_(0), far_(0), V_() {}

    void look_at(const glm::vec3 &eye, const glm::vec3 &center, const glm::vec3 &up);

    void perspective(float fov, float aspect, float near, float far);

    void set_aspect(float aspect);

    glm::mat4 view() const;

    glm::mat4 projection() const;

    void zoom(float y_offset);

private:
    float fov_;
    float aspect_;
    float near_;
    float far_;

    glm::mat4 V_;
};

#endif //GRAPHICS3DCODE_CAMERA_H