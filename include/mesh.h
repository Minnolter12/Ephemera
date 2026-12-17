#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

typedef struct Mesh {
    GLuint vbo;
    GLuint vao;
    GLuint ebo;
} Mesh;

Mesh* create_mesh(
    const GLfloat* const vertices, 
    const size_t vbo_size,
    const GLenum vbo_buffer_type,
    const GLenum vbo_draw_type,
    const GLuint* const indices, 
    const GLenum ebo_buffer_type,
    const GLenum ebo_draw_type,
    const GLuint ebo_size,
    const int index,
    const int size,
    const GLenum type,
    const GLboolean normalize,
    const GLsizei stride,
    const void* offset
);

void free_meshes(Mesh* mesh);