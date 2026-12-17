#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

typedef struct Shader {
    GLuint id;
} Shader;

Shader* create_shader(
    const char* const vert_path,
    const char* const frag_path
);

void free_shader(Shader* shader);