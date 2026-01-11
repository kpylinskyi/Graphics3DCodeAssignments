//
// texture.cpp
//

#include "texture.h"
#include <iostream>
#include "stb/stb_image.h"
#include "Application/utils.h"
#include "spdlog/spdlog.h"

namespace xe {

    GLuint create_texture(const std::string &name, bool is_sRGB) {
        SPDLOG_INFO("Attempting to load texture: {}", name);

        stbi_set_flip_vertically_on_load(true);

        GLint width, height, channels;
        const auto img = stbi_load(name.c_str(), &width, &height, &channels, 0);

        if (!img) {
            SPDLOG_ERROR("Could not read image from file `{}'", name);
            std::cerr << "Could not read image from file `" << name << "'\n";
            return 0;
        }

        SPDLOG_INFO("Loaded a {}x{} texture with {} channels", width, height, channels);
        std::cout << "Loaded a " << width << "x" << height << " texture with "
                  << channels << " channels\n";

        GLuint texture;
        OGL_CALL(glGenTextures(1, &texture));
        OGL_CALL(glBindTexture(GL_TEXTURE_2D, texture));
        OGL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
        OGL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));

        GLenum internal_format = is_sRGB ? GL_SRGB : GL_RGB;

        OGL_CALL(glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height,
                              0, GL_RGB, GL_UNSIGNED_BYTE, img));

        stbi_image_free(img);

        OGL_CALL(glBindTexture(GL_TEXTURE_2D, 0));

        SPDLOG_INFO("Created texture with handle: {}", texture);

        return texture;
    }

}