#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include "include/mesh.h"
#include <stdlib.h>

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
) {
    Mesh* mesh = malloc(sizeof(Mesh));
    if (mesh == NULL) {
        printf("Unable to allocate memory for Mesh!");
        return NULL;
    }

    glGenBuffers(1, &(mesh->vbo));
    glBindBuffer(vbo_buffer_type, mesh->vbo);
    glBufferData(vbo_buffer_type, vbo_size, vertices, vbo_draw_type);

    glGenVertexArrays(1, &(mesh->vao));
    glBindVertexArray(mesh->vao);
    glVertexAttribPointer(index, size, type, normalize, stride, offset);
    glEnableVertexAttribArray(index);

    glGenBuffers(1, &(mesh->ebo));

    glBindBuffer(ebo_buffer_type, mesh->ebo);
    glBufferData(ebo_buffer_type, ebo_size, indices, ebo_draw_type);
    glBindVertexArray(0);

    return mesh;
}

void free_meshes(Mesh* mesh) {
    if (mesh == NULL) return;

    glDeleteVertexArrays(1, &mesh->vao);
    glDeleteBuffers(1, &mesh->vbo);
    glDeleteBuffers(1, &mesh->ebo);

    free(mesh);
    mesh = NULL;
    return;
}