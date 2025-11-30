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

    glm::mat3 rotation(float angle, const glm::vec3 &axis) {
        auto u = glm::normalize(axis);
        auto s = std::sin(angle);
        auto c = std::cos(angle);

        return glm::mat3(
            c + u.x * u.x * (1.0f - c),
            u.y * u.x * (1.0f - c) + u.z * s,
            u.z * u.x * (1.0f - c) - u.y * s,

            u.x *u.y*(1.0f-c)-u.z *s,
            c + u.y*u.y *(1.0f-c),
            u.z*u.y*(1.0f-c)+u.x*s,

            u.x*u.z*(1.0f -c)+ u.y*s,
            u.y*u.z*(1.0f-c)-u.x*s,
            c+u.z*u.z*(1.0f -c)
        );
    }
}

namespace xe {
    class Camera {
    public:
        Camera() : fov_(0), aspect_(0), near_(0), far_(0) {}

        void look_at(const glm::vec3 &eye, const glm::vec3 &center, const glm::vec3 &up);

        void perspective(float fov, float aspect, float near, float far);

        void set_aspect(float aspect);

        glm::mat4 view() const;

        glm::mat4 projection() const;

        void zoom(float y_offset);

        void rotate_around_point(float angle, const glm::vec3 &axis, const glm::vec3 &point);

        void rotate_around_center(float angle, const glm::vec3 &axis);

        glm::vec3 x() const { return x_; }
        glm::vec3 y() const { return y_; }
        glm::vec3 z() const { return z_; }
        glm::vec3 position() const { return position_; }
        glm::vec3 center() const { return center_; }

    private:
        float fov_;
        float aspect_;
        float near_;
        float far_;

        glm::vec3 position_;
        glm::vec3 center_;

        glm::vec3 x_;
        glm::vec3 y_;
        glm::vec3 z_;
    };
}

#endif //GRAPHICS3DCODE_CAMERA_H