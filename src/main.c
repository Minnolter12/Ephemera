#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "include/mesh.h"
#include "include/window.h"
#include "include/shader.h"


int main() {
    GLFWwindow* window = create_window(800, 600, "Learn OpenGL");
    if (!(window)) return -1;

    GLfloat vertices[] = {
        0.5f,  0.5f, 0.0f,  // 0: Top Right
        0.5f, -0.5f, 0.0f,  // 1: Bottom Right
        -0.5f, -0.5f, 0.0f,  // 2: Bottom Left
        -0.5f,  0.5f, 0.0f   // 3: Top Left
    };

    GLuint indices[] = { 0, 1, 3, 1, 2, 3 };

    Mesh* quad_mesh = create_mesh(
        vertices, sizeof(vertices), GL_ARRAY_BUFFER, GL_STATIC_DRAW,
        indices, GL_ELEMENT_ARRAY_BUFFER, GL_STATIC_DRAW, sizeof(indices),
        0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (void *)0
    );
    Shader* mesh_shader =  create_shader(
        "shaders/shader.vert", "shaders/shader.frag"
    );
    

    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(mesh_shader->id);
        glBindVertexArray(quad_mesh->vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);


        glfwSwapBuffers(window);
    }

    free_meshes(quad_mesh);
    free_shader(mesh_shader);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}