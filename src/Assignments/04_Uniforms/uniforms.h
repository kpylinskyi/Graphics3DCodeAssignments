//
// Created by kpylinskyi on 10/11/25.
//

#ifndef GRAPHICS3DCODE_UNIFORMS_H
#define GRAPHICS3DCODE_UNIFORMS_H

/**
 * @brief Mixer uniform buffer for color blending (std140 layout)
 *
 * Matches the "Mixer" uniform block in the fragment shader.
 * Padding is required to satisfy std140 alignment rules where vec3
 * must be aligned to 16-byte boundaries.
 *
 * @param strength    Blending strength (0.0 - 1.0)
 * @param mix_color   RGB color to blend with vertex colors
 *
 */
struct Mixer {
    float strength;      /// offset 0 (4 bytes)
    float padding[3];    /// offsets 4, 8, 12 (padding to align next element)
    float mix_color[3];  /// offsets 16, 20, 24 (array aligned to 16-byte boundary)
    float padding2;      /// offset 28 (completes the vec3)

    // Constructor for convenience
    explicit Mixer(const float strength = 0.0f, const float r = 0.0f, const float g = 0.0f, const float b = 0.0f)
        : strength(strength)
        , padding{0.0f, 0.0f, 0.0f}
        , mix_color{r, g, b}
        , padding2(0.0f)
    {}
};

#endif //GRAPHICS3DCODE_UNIFORMS_H