#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include "stdio.h"
#include "math.h"

#include "os.cpp"
#include "shader.cpp"


static void main_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

static void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    // 0,0 lower left corner
    glViewport(0, 0, width, height);
}

float vertices[] = {
    // triangle 1
    -0.0f, 0.5f, 0.0f, /* top */ 1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, 0.0f, /* left */ 0.0f, 1.0f, 0.0f,
     0.5f, -0.5f, 0.0f, /* right */ 0.0f, 0.0f, 1.0f,
};

int main() {
    if (!glfwInit()) {
        fprintf(stderr, "ERROR: failed to init glfw\n");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(800, 800, "exercies 1", NULL, NULL);
    if (!window) {
        fprintf(stderr, "ERROR: failed to create window\n");
        return -1;
    }

    glfwMakeContextCurrent(window);
    gladLoadGL();

    glfwSetKeyCallback(window, main_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(sizeof(float) * 3));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    Shader our_shader = create_shader("../2.vs", "../2.fs");

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader_use(our_shader);

        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}