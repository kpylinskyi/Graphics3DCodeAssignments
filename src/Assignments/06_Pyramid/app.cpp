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
    // Create shader program
    auto program = xe::utils::create_program({
        {GL_VERTEX_SHADER,   std::string(PROJECT_DIR) + "/shaders/base_vs.glsl"},
        {GL_FRAGMENT_SHADER, std::string(PROJECT_DIR) + "/shaders/base_fs.glsl"}
    });

    if (!program) {
        SPDLOG_CRITICAL("Invalid program");
        exit(-1);
    }

    // Pyramid geometry: 14 vertices
    // Format: x, y, z, r, g, b
    const std::vector<GLfloat> vertices = {
        // Base Square (gray) - 4 vertices
        -1.0f, -1.0f, 0.0f,   0.5f, 0.5f, 0.5f,  // 0
         1.0f, -1.0f, 0.0f,   0.5f, 0.5f, 0.5f,  // 1
         1.0f,  1.0f, 0.0f,   0.5f, 0.5f, 0.5f,  // 2
        -1.0f,  1.0f, 0.0f,   0.5f, 0.5f, 0.5f,  // 3

        // Front face (yellow) - 3 vertices
        -1.0f, -1.0f, 0.0f,   1.0f, 1.0f, 0.0f,  // 4
         1.0f, -1.0f, 0.0f,   1.0f, 1.0f, 0.0f,  // 5
         0.0f,  0.0f, 1.0f,   1.0f, 1.0f, 0.0f,  // 6

        // Right face (red) - 3 vertices
         1.0f, -1.0f, 0.0f,   1.0f, 0.0f, 0.0f,  // 7
         1.0f,  1.0f, 0.0f,   1.0f, 0.0f, 0.0f,  // 8
         0.0f,  0.0f, 1.0f,   1.0f, 0.0f, 0.0f,  // 9

        // Back face (blue) - 3 vertices
         1.0f,  1.0f, 0.0f,   0.0f, 0.0f, 1.0f,  // 10
        -1.0f,  1.0f, 0.0f,   0.0f, 0.0f, 1.0f,  // 11
         0.0f,  0.0f, 1.0f,   0.0f, 0.0f, 1.0f,  // 12

        // Left face (green) - 3 vertices
        -1.0f,  1.0f, 0.0f,   0.0f, 1.0f, 0.0f,  // 13
        -1.0f, -1.0f, 0.0f,   0.0f, 1.0f, 0.0f,  // 14
         0.0f,  0.0f, 1.0f,   0.0f, 1.0f, 0.0f,  // 15
    };

    const std::vector<GLubyte> indices = {
        // Base
        0, 2, 1,
        0, 3, 2,

        // Front face (yellow)
        4, 5, 6,

        // Right face (red)
        7, 8, 9,

        // Back face (blue)
        10, 11, 12,

        // Left face (green)
        13, 14, 15,
    };

    // Create and populate Vertex Buffer Object (VBO)
    GLuint vbo;
    OGL_CALL(glCreateBuffers(1, &vbo));
    OGL_CALL(glNamedBufferData(vbo, vertices.size() * sizeof(GLfloat),
                               vertices.data(), GL_STATIC_DRAW));

    // Create and populate Element Buffer Object (EBO)
    GLuint ebo;
    OGL_CALL(glCreateBuffers(1, &ebo));
    OGL_CALL(glNamedBufferData(ebo, indices.size() * sizeof(GLubyte),
                               indices.data(), GL_STATIC_DRAW));

    // Create Uniform Buffer for PVM matrix
    OGL_CALL(glCreateBuffers(1, &u_pvm_));
    OGL_CALL(glNamedBufferData(u_pvm_, sizeof(Transformation),
                               nullptr, GL_DYNAMIC_DRAW));

    // Create and configure Vertex Array Object (VAO)
    OGL_CALL(glGenVertexArrays(1, &vao_));
    OGL_CALL(glBindVertexArray(vao_));

    // Bind buffers
    OGL_CALL(glBindBuffer(GL_ARRAY_BUFFER, vbo));
    OGL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo));

    // Configure vertex attributes
    // Attribute 0: Position (x, y, z)
    OGL_CALL(glEnableVertexAttribArray(0));
    OGL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                                   6 * sizeof(GLfloat),
                                   reinterpret_cast<GLvoid*>(0)));

    // Attribute 1: Color (r, g, b)
    OGL_CALL(glEnableVertexAttribArray(1));
    OGL_CALL(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
                                   6 * sizeof(GLfloat),
                                   reinterpret_cast<GLvoid*>(3 * sizeof(GLfloat))));

    OGL_CALL(glBindVertexArray(0));

    // Bind uniform buffer
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 0, u_pvm_));

    // Set clear color
    OGL_CALL(glClearColor(0.81f, 0.81f, 0.81f, 1.0f));

    // Set viewport
    auto [w, h] = frame_buffer_size();
    OGL_CALL(glViewport(0, 0, w, h));

    // Use shader program
    OGL_CALL(glUseProgram(program));

    // Enable back-face culling
    OGL_CALL(glEnable(GL_CULL_FACE));

    // Enable depth-buffer
    OGL_CALL(glEnable(GL_DEPTH_TEST));
}

void SimpleShapeApplication::frame() {
    auto [frame_w, frame_h] = frame_buffer_size();

    // Handle keyboard navigation
    handle_navigation();

    // Create projection matrix with adjustable FOV
    const auto projection_mat = glm::perspective(
        glm::radians(camera_state_.fov),                // Adjustable field of view
        static_cast<float>(frame_w) / frame_h,          // Aspect ratio
        0.1f,                                           // Near plane
        20.0f                                           // Far plane
    );

    // Calculate camera position based on distance and angle
    const glm::vec3 camera_pos(
        camera_state_.distance * std::sin(camera_state_.angle),
        -camera_state_.distance * std::cos(camera_state_.angle),
        camera_state_.height
    );

    // Create view matrix with orbiting camera
    const auto view_mat = glm::lookAt(
        camera_pos,                     // Camera position (orbiting)
        glm::vec3(0.0f, 0.0f, 0.0f),   // Look at origin
        glm::vec3(0.0f, 0.0f, 1.0f)    // Up vector (Z-up)
    );

    // Create model matrix with rotation, scale, and translation
    auto model_mat = glm::mat4(1.0f);
    model_mat = glm::translate(model_mat, model_state_.position);
    model_mat = glm::rotate(model_mat, model_state_.rotation, glm::vec3(0.0f, 0.0f, 1.0f));
    model_mat = glm::scale(model_mat, glm::vec3(model_state_.scale));

    // Combine into PVM matrix
    const Transformation pvm(projection_mat, view_mat, model_mat);


    // Update uniform buffer
    OGL_CALL(glNamedBufferSubData(u_pvm_, 0, sizeof(Transformation),
                                  reinterpret_cast<const void*>(&pvm)));

    // Render the house
    OGL_CALL(glBindVertexArray(vao_));
    OGL_CALL(glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_BYTE, nullptr));
    OGL_CALL(glBindVertexArray(0));
}

// Adding this to fly around the pyramid.
void SimpleShapeApplication::handle_navigation() {
    // Camera distance (Q/E)
    if (glfwGetKey(window_, GLFW_KEY_TAB) == GLFW_PRESS)
        camera_state_.distance += 0.01f;
    if (glfwGetKey(window_, GLFW_KEY_E) == GLFW_PRESS)
        camera_state_.distance = std::max(0.01f, camera_state_.distance - 0.01f);

    // Camera rotation around model (A/D)
    if (glfwGetKey(window_, GLFW_KEY_A) == GLFW_PRESS)
        camera_state_.angle += 0.02f;
    if (glfwGetKey(window_, GLFW_KEY_D) == GLFW_PRESS)
        camera_state_.angle -= 0.02f;

    // Camera height (W/S)
    if (glfwGetKey(window_, GLFW_KEY_W) == GLFW_PRESS)
        camera_state_.height += 0.01f;
    if (glfwGetKey(window_, GLFW_KEY_S) == GLFW_PRESS)
        camera_state_.height -= 0.01f;

    // Model rotation (J/L)
    if (glfwGetKey(window_, GLFW_KEY_J) == GLFW_PRESS)
        model_state_.rotation += 0.02f;
    if (glfwGetKey(window_, GLFW_KEY_L) == GLFW_PRESS)
        model_state_.rotation -= 0.02f;

    // Model scale (I/K)
    if (glfwGetKey(window_, GLFW_KEY_I) == GLFW_PRESS)
        model_state_.scale += 0.01f;
    if (glfwGetKey(window_, GLFW_KEY_K) == GLFW_PRESS)
        model_state_.scale = std::max(0.1f, model_state_.scale - 0.01f);

    // Model position (Arrow keys)
    if (glfwGetKey(window_, GLFW_KEY_UP) == GLFW_PRESS)
        model_state_.position.y += 0.01f;
    if (glfwGetKey(window_, GLFW_KEY_DOWN) == GLFW_PRESS)
        model_state_.position.y -= 0.01f;
    if (glfwGetKey(window_, GLFW_KEY_LEFT) == GLFW_PRESS)
        model_state_.position.x -= 0.01f;
    if (glfwGetKey(window_, GLFW_KEY_RIGHT) == GLFW_PRESS)
        model_state_.position.x += 0.01f;

    // FOV adjustment (Z/X)
    if (glfwGetKey(window_, GLFW_KEY_Z) == GLFW_PRESS)
        camera_state_.fov = std::min(120.0f, camera_state_.fov + 0.5f);
    if (glfwGetKey(window_, GLFW_KEY_X) == GLFW_PRESS)
        camera_state_.fov = std::max(30.0f, camera_state_.fov - 0.5f);

    // Reset (R)
    if (glfwGetKey(window_, GLFW_KEY_R) == GLFW_PRESS) {
        camera_state_ = CameraState{};
        model_state_ = ModelState{};
    }

    // Log (P)
    if (glfwGetKey(window_, GLFW_KEY_P) == GLFW_PRESS) {
        log_pvm_state(camera_state_, model_state_);
    }
}