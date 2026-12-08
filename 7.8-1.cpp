#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include "stdio.h"
#include "math.h"

#define  STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

#include "os.cpp"
#include "shader.cpp"

static float mix_value = 0.2f;

static void main_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    if (key == GLFW_KEY_UP && action == GLFW_PRESS) {
        mix_value = mix_value + 0.1f;
    }

    if (key == GLFW_KEY_DOWN && action == GLFW_PRESS) {
        mix_value = mix_value - 0.1f;
    }
}

static void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    // 0,0 lower left corner
    glViewport(0, 0, width, height);
}

float vertices[] = {
    // triangle 1
    -0.5f, 0.5f, 0.0f,  /* top left */     1.0f, 0.0f, 0.0f, /* colors*/ 0.5f, 0.7f, /* texture top left */
    -0.5f, -0.5f, 0.0f, /* bottom left */  0.0f, 1.0f, 0.0f, /* colors*/ 0.5f, 0.5f, /* texture bottom left */
     0.5f, -0.5f, 0.0f, /* bottom right */ 0.0f, 0.0f, 1.0f, /* colors*/ 0.7f, 0.5f, /* texture bottom right */
     0.5f, 0.5f, 0.0f, /* top right */    1.0f, 1.0f, 0.0f, /* colors*/  0.7f, 0.7f,  /* texture top right */
};

unsigned int indices[] = {
    0, 1, 2,
    2, 3, 0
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

    GLuint ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(sizeof(float) * 3));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(sizeof(float) * 6));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    Shader our_shader = create_shader("../7.8-1.vs", "../7.8-1.fs");

    GLuint texture1;
    glGenTextures(1, &texture1);
    glBindTexture(GL_TEXTURE_2D, texture1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    {
        int width, height, channels;
        stbi_set_flip_vertically_on_load(true);
        unsigned char *data = stbi_load("container.jpg", &width, &height, &channels, 0);
        if (data) {


            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            stbi_image_free(data);
        } else {
            fprintf(stderr, "ERROR: failed to load texture1\n");
            return -1;
        }
    }

    GLuint texture2;
    glGenTextures(1, &texture2);
    glBindTexture(GL_TEXTURE_2D, texture2);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    {
        int width, height, channels;
        stbi_set_flip_vertically_on_load(true);
        unsigned char *data = stbi_load("awesomeface.png", &width, &height, &channels, 0);
        if (data) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            stbi_image_free(data);
        } else {
            fprintf(stderr, "ERROR: failed to load texture2\n");
            return -1;
        }
    }

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader_use(our_shader);
        shader_set_int(our_shader, "u_texture1", 0);
        shader_set_int(our_shader, "u_texture2", 1);
        shader_set_float(our_shader, "u_mix_value", mix_value);

        // bind the texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);

        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}