#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include "stdio.h"

static void main_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

static void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    // 0,0 lower left corner
    glViewport(0, 0, width, height);
}

const char *vertex_shader_source = "#version 330 core\n"
    "layout (location = 0) in vec3 in_pos;\n"
    "void main() {\n"
    "   gl_Position = vec4(in_pos.xyz, 1.0f);\n"
    "}\0";

const char *fragment_shader_source1 = "#version 330 core\n"
    "out vec4 out_color;\n"
    "void main() {\n"
    "   out_color = vec4(8.0f, 0.3f, 0.3f, 1.0f);\n"
    "}\0";

const char *fragment_shader_source2 = "#version 330 core\n"
    "out vec4 out_color;\n"
    "void main() {\n"
    "   out_color = vec4(1.0f, 1.0f, 0.0f, 1.0f);\n"
    "}\0";

int main() {
    if (!glfwInit()) {
        fprintf(stderr, "ERROR: failed to init glfw\n");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(800, 800, "exercies 2", NULL, NULL);
    if (!window) {
        fprintf(stderr, "ERROR: failed to create window\n");
        return -1;
    }

    glfwMakeContextCurrent(window);
    gladLoadGL();

    glfwSetKeyCallback(window, main_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    const float first_triangle[] = {
        -0.5f, 0.5f, 0.0f, // top
        -1.0f, 0.0f, 0.0f, // left
         0.0f, 0.0f, 0.0f, // right
    };

    const float second_triangle[] = {
        0.5f, 0.5f, 0.0f, // top
        0.0f, 0.0f, 0.0f, // left
        1.0f, 0.0f, 0.0f, // right
    };

    GLuint vao[2];
    glGenVertexArrays(2, vao);

    glBindVertexArray(vao[0]);
    {
        GLuint vbo;
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(first_triangle), first_triangle, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);
    }

    glBindVertexArray(vao[1]);
    {
        GLuint vbo;
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(second_triangle), second_triangle, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);
    }

    GLuint vertex_shader;
    GLuint fragment_shader1;
    GLuint fragment_shader2;

    GLuint shader_program1;
    GLuint shader_program2;

    vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    fragment_shader1 = glCreateShader(GL_FRAGMENT_SHADER);
    fragment_shader2 = glCreateShader(GL_FRAGMENT_SHADER);
    shader_program1 = glCreateProgram();
    shader_program2 = glCreateProgram();

    glShaderSource(vertex_shader, 1, &vertex_shader_source, NULL);
    glShaderSource(fragment_shader1, 1, &fragment_shader_source1, NULL);
    glShaderSource(fragment_shader2, 1, &fragment_shader_source2, NULL);

    glCompileShader(vertex_shader);
    int ok;
    char info_log[512];
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(vertex_shader, 512, NULL, info_log);
        fprintf(stderr, "ERROR: failed to compile vertex shader: %s\n", info_log);
        return -1;
    }

    glCompileShader(fragment_shader1);
    glGetShaderiv(fragment_shader1, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(fragment_shader1, 512, NULL, info_log);
        fprintf(stderr, "ERROR: failed to compile fragment shader: %s\n", info_log);
        return -1;
    }

    glCompileShader(fragment_shader2);
    glGetShaderiv(fragment_shader2, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(fragment_shader2, 512, NULL, info_log);
        fprintf(stderr, "ERROR: failed to compile fragment shader: %s\n", info_log);
        return -1;
    }

    glAttachShader(shader_program1, vertex_shader);
    glAttachShader(shader_program1, fragment_shader1);

    glAttachShader(shader_program2, vertex_shader);
    glAttachShader(shader_program2, fragment_shader2);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader1);
    glDeleteShader(fragment_shader2);

    glLinkProgram(shader_program1);
    glLinkProgram(shader_program2);

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_program1);

        glBindVertexArray(vao[0]);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glUseProgram(shader_program2);
        glBindVertexArray(vao[1]);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}