//
// Created by kpylinskyi on 12/7/25.
//

#ifndef GRAPHICS3DCODE_KDMATERIAL_H
#define GRAPHICS3DCODE_KDMATERIAL_H
#include "AbstractMaterial.h"

namespace xe {
    class  KdMaterial : public AbstractMaterial<KdMaterial> {
    public:
        KdMaterial(const glm::vec4& Kd, bool use_vertex_colors);

        static void init();

        static constexpr glm::vec4 COLOR_GRAY = {0.5f, 0.5f, 0.5f, 1.0f};
        static constexpr glm::vec4 COLOR_RED = {1.0f, 0.0f, 0.0f, 1.0f};
        static constexpr glm::vec4 COLOR_YELLOW = {1.0f, 1.0f, 0.0f, 1.0f};
        static constexpr glm::vec4 COLOR_GREEN = {0.0f, 1.0f, 0.0f, 1.0f};
        static constexpr glm::vec4 COLOR_BLUE = {0.0f, 0.0f, 1.0f, 1.0f};

        void bind() const override;
        void unbind() const override;

    private:
        const glm::vec4 Kd_;
        const GLuint use_vertex_colors_;
    };
}



#endif //GRAPHICS3DCODE_KDMATERIAL_H