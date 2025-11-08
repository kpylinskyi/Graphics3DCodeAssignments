//
// Created by kpylinskyi on 10/11/25.
//

#ifndef GRAPHICS3DCODE_UNIFORMS_H
#define GRAPHICS3DCODE_UNIFORMS_H

#include "glm/glm.hpp"

/**
 * @brief Mixer uniform buffer for color blending (std140 layout)
 *
 * Matches the "Mixer" uniform block in the fragment shader.
 * Padding is required to satisfy std140 alignment rules where vec3
 * must be aligned to 16-byte boundaries.
 *
 * Memory layout (32 bytes total):
 * [strength][pad][pad][pad] | [r][g][b][pad]
 *  0        4    8    12      16 20 24 28
 *
 * std140 rules applied:
 * - Rule 1: float aligned to 4 bytes
 * - Rule 3: vec3 (array of 3 floats) aligned to 16-byte boundary
 *
 * @param strength    Blending strength (0.0 - 1.0)
 * @param mix_color   RGB color to blend with vertex colors
 *
 */
struct Mixer {
    float strength;      ///< Blending strength (0.0 = original, 1.0 = mix_color) - offset 0
    float padding1[3];    ///< Padding to align mix_color to 16-byte boundary - offsets 4, 8, 12
    float mix_color[3];  ///< RGB color to blend (0.0 - 1.0) - offsets 16, 20, 24
    float padding2;      ///< Padding to complete std140 alignment - offset 28

    /**
     * @brief Construct a Mixer uniform buffer
     * @param strength Blending strength (0.0 to 1.0)
     * @param r Red component (0.0 to 1.0)
     * @param g Green component (0.0 to 1.0)
     * @param b Blue component (0.0 to 1.0)
     */
    explicit Mixer(const float strength = 0.0f, const float r = 0.0f, const float g = 0.0f, const float b = 0.0f)
        : strength(strength)
        , padding1{0.0f, 0.0f, 0.0f}
        , mix_color{r, g, b}
        , padding2(0.0f)
    {}
};

/**
 * @brief Transformation uniform buffer for 2D transformations (std140 layout)
 */
struct Transformation {
    glm::mat4 PVM;

    /**
     * @brief Construct a Transformation uniform buffer
     */
    explicit Transformation(const glm::mat4& PVM)
    : PVM{PVM}
    {}

    explicit Transformation(const glm::mat4& projection_mat, const glm::mat4& view_mat, const glm::mat4& model_mat)
    : PVM{projection_mat * view_mat * model_mat}
    {}
};

#endif //GRAPHICS3DCODE_UNIFORMS_H