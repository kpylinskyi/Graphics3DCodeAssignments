//
// Created by kpylinskyi on 11/8/25.
//

#ifndef GRAPHICS3DCODE_PVM_STATE_H
#define GRAPHICS3DCODE_PVM_STATE_H
#include <iomanip>
#include <iostream>

#include "glm/vec3.hpp"

// Camera state structure
struct CameraState {
    float distance = 0.0001f;
    float angle = 0.0f;
    float height = 2.0f;
    float fov = 90.0f;

    void log() const {
        std::cout << "Camera State:\n"
                  << "  Distance: " << std::fixed << std::setprecision(2) << distance << "\n"
                  << "  Angle: " << angle << " rad (" << (angle * 180.0f / 3.14159f) << " deg)\n"
                  << "  Height: " << height << "\n"
                  << "  FOV: " << fov << " deg\n";
    }
};

// Model state structure
struct ModelState {
    float rotation = 0.0f;
    float scale = 1.0f;
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);

    void log() const {
        std::cout << "Model State:\n"
                  << "  Position: (" << std::fixed << std::setprecision(2)
                  << position.x << ", " << position.y << ", " << position.z << ")\n"
                  << "  Rotation: " << rotation << " rad (" << (rotation * 180.0f / 3.14159f) << " deg)\n"
                  << "  Scale: " << scale << "\n";
    }
};

// Helper function to log both states
inline void log_pvm_state(const CameraState& camera, const ModelState& model) {
    std::cout << "\n========== PVM State ==========\n";
    camera.log();
    std::cout << "\n";
    model.log();
    std::cout << "==============================\n\n";
}

#endif //GRAPHICS3DCODE_PVM_STATE_H