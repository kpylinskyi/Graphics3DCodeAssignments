//
// Created by kpylinskyi on 1/11/26.
//

#ifndef GRAPHICS3DCODE_TEXTURE_H
#define GRAPHICS3DCODE_TEXTURE_H
#include <string>

#include "glad/gl.h"

namespace xe {
    GLuint create_texture(const std::string &name, bool is_sRGB = true);

}

#endif //GRAPHICS3DCODE_TEXTURE_H