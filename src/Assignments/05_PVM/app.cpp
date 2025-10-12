//
// Created by pbialas on 25.09.2020.
//


#include "app.h"

#include <vector>

#include "spdlog/spdlog.h"

#include "glad/gl.h"

#include "Application/utils.h"

#include "uniforms.h"
#include "glm/gtc/matrix_transform.hpp"

void SimpleShapeApplication::init() {

    auto program = xe::utils::create_program(
            {
                    {GL_VERTEX_SHADER,   std::string(PROJECT_DIR) + "/shaders/base_vs.glsl"},
                    {GL_FRAGMENT_SHADER, std::string(PROJECT_DIR) + "/shaders/base_fs.glsl"}
            });


    if (!program) {
        SPDLOG_CRITICAL("Invalid program");
        exit(-1);
    }

    // This set up an OpenGL viewport of the size of the whole rendering window.
    auto [frame_width, frame_height] = frame_buffer_size();

    // A vector containing the x,y,z vertex coordinates and r,g,b vertex colors for the triangles.
    const std::vector<GLfloat> vertices = {
        // Vertex 0: top-left (red)
        -0.5f, 0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
        // Vertex 1: top-right (red)
        0.5f, 0.0f, 0.0f,    1.0f, 0.0f, 0.0f,
        // Vertex 2: top center (red)
        0.0f, 0.5f, 0.0f,    1.0f, 0.0f, 0.0f,

        // Vertex 3: bottom-left (green)
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
        // Vertex 4: bottom-right (green)
        0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,
        // Vertex 5: top-right (green)
        0.5f, 0.0f, 0.0f,    0.0f, 1.0f, 0.0f,

        // Vertex 6: top-left (green)
        -0.5f, 0.0f, 0.0f,   0.0f, 1.0f, 0.0f,
    };

    // Index buffer - defines triangles by referencing vertex indices
    const std::vector<GLubyte> indices = {
        // Triangle 1: roof (red)
        0, 1, 2,
        // Triangle 2: right body (green)
        3, 4, 5,
        // Triangle 3: left body (green)
        3, 5, 6,
    };

    // Uniforms
    const Mixer mixer(0.5f, 0.0f, 0.0f, 1.0f);

    // Transformations
    // Projection matrix
    auto projection_mat = glm::perspective(
        glm::radians(45.0f),                                         // fovy: Field of view angle (vertical) in radians
        static_cast<float>(frame_width) / static_cast<float>(frame_height), // aspect: Aspect ratio (width/height)
        0.1f,                                                               // near: Near clipping plane distance
        20.0f                                                               // far: Far clipping plane distance
    );
    // View matrix
    auto view_mat = glm::lookAt(
        glm::vec3(0.0f, -2.0f, 2.0f),   // eye: Camera position
        glm::vec3(0.0f, 0.0f, 0.0f),    // center: Point camera looks at
        glm::vec3(0.0f, 0.0f, 1.0f)     // up: Up direction vector
    );
    // Model matrix
    auto model_mat = glm::mat4(1.0f);
    model_mat = glm::translate(model_mat, {-1.0f, 1.0f, 0.0f});
    // PVM Matrix
    const Transformation pvm(projection_mat * view_mat * model_mat);

    // Generating the buffer and loading the vertex data into it.
    GLuint v_buffer_handle;
    OGL_CALL(glCreateBuffers(1, &v_buffer_handle));
    OGL_CALL(glNamedBufferData(v_buffer_handle, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW));

    // Create an Element Buffer Object (EBO) for storing indices
    GLuint i_buffer_handle;
    OGL_CALL(glCreateBuffers(1, &i_buffer_handle));
    OGL_CALL(glNamedBufferData(i_buffer_handle, indices.size() * sizeof(GLubyte), indices.data(), GL_STATIC_DRAW));

    // Create a Uniform Mixer Buffer.
    GLuint u_mixer_buffer_handle;
    OGL_CALL(glCreateBuffers(1, &u_mixer_buffer_handle));
    OGL_CALL(glNamedBufferData(u_mixer_buffer_handle, sizeof(Mixer), reinterpret_cast<const void*>(&mixer), GL_STATIC_DRAW));

    // Create a Uniform Transformations Buffer.
    GLuint u_transformations_buffer_handle;
    OGL_CALL(glCreateBuffers(1, &u_transformations_buffer_handle));
    // Just passing structure object, it's already satisfy std140 alignment rules.
    OGL_CALL(glNamedBufferData(u_transformations_buffer_handle, sizeof(Transformation), reinterpret_cast<const void*>(&pvm), GL_STATIC_DRAW));

    // Bind the buffer to binding point 1
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 1, u_transformations_buffer_handle));

    OGL_CALL(glGenVertexArrays(1, &vao_));
    OGL_CALL(glBindVertexArray(vao_));
    // Bind VBO
    OGL_CALL(glBindBuffer(GL_ARRAY_BUFFER, v_buffer_handle));
    // Bind EBO
    OGL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, i_buffer_handle));
    // Bind Uniform Mixer
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 0, u_mixer_buffer_handle));
    // Bind Uniform Transformations
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 1, u_transformations_buffer_handle));

    // Vertex positions (x, y, z)
    OGL_CALL(glEnableVertexAttribArray(0));
    OGL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
                                   reinterpret_cast<GLvoid *>(0)));

    // Vertex colors (r, g, b)
    OGL_CALL(glEnableVertexAttribArray(1));
    OGL_CALL(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
                                   reinterpret_cast<GLvoid *>(3 * sizeof(GLfloat))));

    OGL_CALL(glBindVertexArray(0));
    //end of vao "recording"

    // Setting the background color of the rendering window,
    OGL_CALL(glClearColor(0.81f, 0.81f, 0.81f, 1.0f));

    OGL_CALL(glViewport(0, 0, frame_width, frame_height));

    OGL_CALL(glUseProgram(program));
}

void SimpleShapeApplication::frame() {
    OGL_CALL(glBindVertexArray(vao_));
    OGL_CALL(glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_BYTE, nullptr));
    OGL_CALL(glBindVertexArray(0));
}
