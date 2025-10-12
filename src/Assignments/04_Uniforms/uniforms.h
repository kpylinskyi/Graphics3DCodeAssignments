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
 *
 * Matches the "Transformations" uniform block in the vertex shader.
 * Padding is required to satisfy std140 alignment rules where vec2
 * must be aligned to 8-byte boundaries, and each vec2 in a uniform block
 * is padded to 16 bytes in std140 layout.
 *
 * Memory layout (64 bytes total):
 * [scale_x][scale_y][pad][pad] | [trans_x][trans_y][pad][pad] |
 *  0       4        8    12      16       20       24   28
 * [rot00][rot01][pad][pad] | [rot10][rot11][pad][pad]
 *  32    36     40   44      48    52     56   60
 *
 * std140 rules applied:
 * - Rule 2: vec2 aligned to 8 bytes, but padded to 16 bytes in uniform blocks
 * - Rule 4: Each element of this array is aligned to a 16-byte boundary
 * - Rule 5: mat2 treated as array of 2 vec2 columns, each padded to 16 bytes
 *
 * Transformations are applied in order: scale → rotate → translate
 *
 * @param scale        2D scale factors (x, y)
 * @param translation  2D translation offset (x, y)
 * @param rotation     2x2 rotation matrix (column-major)
 *
 */
struct Transformation {
    float scale[2];         ///< Scale factors (x, y) - offsets 0, 4
    float padding1[2];      ///< Padding to 16-byte boundary - offsets 8, 12
    float translation[2];   ///< Translation offset (x, y) - offsets 16, 20
    float padding2[2];      ///< Padding to 16-byte boundary - offsets 24, 28
    float rotation_col1[2]; ///< Rotation matrix column 1 [m00, m01] - offsets 32, 36
    float padding3[2];      ///< Padding to 16-byte boundary - offsets 40, 44
    float rotation_col2[2]; ///< Rotation matrix column 2 [m10, m11] - offsets 48, 52
    float padding4[2];      ///< Padding to 16-byte boundary - offsets 56, 60

    /**
     * @brief Construct a Transformation uniform buffer
     * @param scale       Scale factors (default: uniform scale of 1.0)
     * @param translation Translation offset (default: no translation)
     * @param rotation    2x2 rotation matrix in column-major order (default: identity/no rotation)
     */
    explicit Transformation(
        const glm::vec2& scale = glm::vec2(1.0f),
        const glm::vec2& translation = glm::vec2(0.0f),
        const glm::mat2& rotation = glm::mat2(1.0f, 0.0f, 0.0f, 1.0f)
    ) :
        scale{scale.x, scale.y},
        padding1{0.0f, 0.0f},
        translation{translation.x, translation.y},
        padding2{0.0f, 0.0f},
        rotation_col1{rotation[0][0], rotation[0][1]},
        padding3{0.0f, 0.0f},
        rotation_col2{rotation[1][0], rotation[1][1]},
        padding4{0.0f, 0.0f}
    {}
};

#endif //GRAPHICS3DCODE_UNIFORMS_H