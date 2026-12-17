#include <glad/glad.h>
#include <stdlib.h>
#include <stdio.h>
#include <GLFW/glfw3.h>
#include "include/shader.h"
#include "include/readShaderFile.h"


void free_shader(Shader* shader) {
    if (shader == NULL) return;

    glDeleteProgram(shader->id);
    free(shader);
    shader = NULL;
    return;
}

Shader* create_shader(
    const char* const vert_path,
    const char* const frag_path
) {

    Shader* shader = malloc(sizeof(Shader));
    if (shader == NULL) return NULL;

    char* vertexCode = readShaderFile(vert_path);
    char* fragmentCode = readShaderFile(frag_path);

    GLuint vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, (const char* const*)&vertexCode, NULL);
    glCompileShader(vertexShader);

    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        printf("VERTEX SHADER ERROR:\n%s\n", infoLog);
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, (const char* const*)&fragmentCode, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        printf("FRAGMENT SHADER ERROR:\n%s\n", infoLog);
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);


    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        printf("SHADER LINK ERROR:\n%s\n", infoLog);
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    shader->id = shaderProgram;

    free(vertexCode);
    free(fragmentCode);
    vertexCode = NULL;
    fragmentCode = NULL;

    return shader;
}