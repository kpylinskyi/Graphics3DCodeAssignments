//
// Created by pbialas on 25.09.2020.
//


#include "app.h"

#include <vector>

#include "spdlog/spdlog.h"

#include "glad/gl.h"

#include "Application/utils.h"

#include "glm/glm.hpp"

#include "glm/gtc/constants.hpp"

#include <glm/gtc/matrix_transform.hpp>  

#include <glm/gtc/type_ptr.hpp>  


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

    std::vector<GLfloat> vertices = {
        //Base
        -0.5f, 0.5f, 0.0f,  0.5f, 0.5f, 0.5f,
        -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, 0.5f,
        0.5f, -0.5f, 0.0f,  0.5f, 0.5f, 0.5f,

        0.5, 0.5, 0.0f,     0.5f,0.5f,0.5f,

        //+x facing side
        0.5f, 0.5f, 0.0f,   1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
        
        //-x facing side
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f,  0.0f, 1.0f, 0.0f,

        //+y facing side
        -0.5f, 0.5f, 0.0f,  0.0f, 0.0f, 1.0f,
        0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, 0.0f,   0.0f, 0.0f, 1.0f, 

        //-y facing side
        -0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f,   1.0f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 0.0f
    };

    std::vector<GLubyte> indices={
        2, 1, 0,
        0, 3, 2, 
        4, 5, 6, 
        7, 8, 9,
        10, 11, 12,
        15, 14, 13
    };  

    glm::mat4 P = glm::perspective( glm::radians(45.0f),
        static_cast<float>(frame_buffer_size().first) / static_cast<float>(frame_buffer_size().second),
        0.1f, 20.0f );
    glm::mat4 V = glm::lookAt(glm::vec3(0.0f, 0.0f, 2.0f),   // eye
                              glm::vec3(0.0f,  0.0f, 0.0f),   // center
                              glm::vec3(0.0f,  1.0f, 0.0f));  // up
    glm::mat4 M(1.0f);
    glm::mat4 PVM=P*V*M;

    // Generating the buffer and loading the vertex data into it.
    GLuint v_buffer_handle;
    OGL_CALL(glCreateBuffers(1, &v_buffer_handle));
    OGL_CALL(glNamedBufferData(v_buffer_handle, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW));

    // Create an Element Buffer Object (EBO) for storing indices
    GLuint i_buffer_handle;
    OGL_CALL(glCreateBuffers(1, &i_buffer_handle));
    OGL_CALL(glNamedBufferData(i_buffer_handle, indices.size() * sizeof(GLubyte), indices.data(), GL_STATIC_DRAW));
    
    //Uniform buffer 
    GLuint u_buffer_handle_1;
    OGL_CALL(glCreateBuffers(1, &u_buffer_handle_1));
    OGL_CALL(glNamedBufferData(u_buffer_handle_1, 16*sizeof(float),NULL, GL_STATIC_DRAW));
    OGL_CALL(glNamedBufferSubData(u_buffer_handle_1, 0*sizeof(float),16*sizeof(float), &PVM[0]));

    OGL_CALL(glGenVertexArrays(1, &vao_));
    OGL_CALL(glBindVertexArray(vao_));
    OGL_CALL(glBindBuffer(GL_ARRAY_BUFFER, v_buffer_handle));
    OGL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, i_buffer_handle));
    OGL_CALL(glBindBufferBase(GL_UNIFORM_BUFFER, 1, u_buffer_handle_1));

    // Vertex positions (x, y, z)
    OGL_CALL(glEnableVertexAttribArray(0));
    OGL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
                                   reinterpret_cast<GLvoid *>(0)));
    
    // Vertex colors (r, g, b)
    OGL_CALL(glEnableVertexAttribArray(1));
    OGL_CALL(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
                                   reinterpret_cast<GLvoid *>(3 * sizeof(GLfloat))));
    OGL_CALL(glBindVertexArray(0));
 
    OGL_CALL(glClearColor(0.81f, 0.81f, 0.8f, 1.0f));

    auto [w, h] = frame_buffer_size();
    OGL_CALL(glViewport(0, 0, w, h));

    OGL_CALL(glUseProgram(program));

    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
}

void SimpleShapeApplication::frame() {
    OGL_CALL(glBindVertexArray(vao_));
    OGL_CALL(glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_BYTE, nullptr));
    OGL_CALL(glBindVertexArray(0));
}