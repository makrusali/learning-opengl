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
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "gl_Position = vec4(aPos.xyz, 1.0);\n"
    "}\0";

const char *fragment_shader_source = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\0";

float vertices[] = {
    -0.5f,  0.5f,  0.0f, // top left
    -0.5f, -0.5f,  0.0f, // bottom left
     0.5f, -0.5f,  0.0, // bottom right
     0.5f,  0.5f,  0.0f // top right
};

unsigned int indices[] = {
    0, 1, 3,
    3, 1, 2
};

int main() {
    GLFWwindow *window;

    if (!glfwInit()) {
        fprintf(stderr, "ERROR: failed to init GLFW\n");
        return -1;
    }

    // tels wich open gl version that we use
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // create a window
    int window_width = 800;
    int window_height = 800;
    window = glfwCreateWindow(window_width, window_height, "Learning Opengl", NULL, NULL);
    if (!window) {
        fprintf(stderr, "ERROR: failed to create window\n");
        glfwTerminate();
        return -1;
    }

    // make gl context is current created window
    glfwMakeContextCurrent(window);

    // load gl functions
    gladLoadGL();

    // set key event and frame buffer size change callback
    glfwSetKeyCallback(window, main_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // generate VBO (vertex buffer object) hold/store the vertices that we send from cpu
    GLuint VBO;
    glGenBuffers(1, &VBO);

    // generate VAO (vertex array object) hold/store the attribute information and pointer to the data that we send, how to interpret them
    GLuint VAO;
    glGenVertexArrays(1, &VAO);

    // generate EBO (element buffer object) hold/store the index (indices) informations
    GLuint EBO;
    glGenBuffers(1, &EBO);

    // Bind VAO to configure its vertex attribute state
    // and element array buffer association.
    // VAO doesn't contain vertex data. It contains the configuration and references needed to access that data.
    glBindVertexArray(VAO);

    // bind the vbo, and upload the data from cpu to gpu
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // bind the ebo, and upload the data from cpu to gpu
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // tels opengl (gpu) how to interpret our data of (GL_ARRAY_BUFER) target
    // this functions is specific to binded GL_ARRAY_BUFFER
    // this correspon on location 0 (first parameter) on the shader program
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    // after that we must enable them to activate that if we want to use the configuration
    glEnableVertexAttribArray(0);

    // compiling and creating shader program
    GLuint vertex_shader;
    GLuint fragment_shader;
    GLuint shader_program;

    vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    shader_program = glCreateProgram();

    glShaderSource(vertex_shader, 1, &vertex_shader_source, NULL);
    glCompileShader(vertex_shader);

    int ok;
    char info_log[512];
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(vertex_shader, 512, NULL, info_log);
        fprintf(stderr, "ERROR: failed to compile vertex shader: %s\n", info_log);
        return -1;
    }

    glShaderSource(fragment_shader, 1, &fragment_shader_source, NULL);
    glCompileShader(fragment_shader);
    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(fragment_shader, 512, NULL, info_log);
        fprintf(stderr, "ERROR: failed to compile fragment shader: %s\n", info_log);
        return -1;
    }

    // put the shader into the program
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    // link the attached shader
    glLinkProgram(shader_program);

    glGetProgramiv(shader_program, GL_LINK_STATUS, &ok);
    if (!ok) {
        glGetProgramInfoLog(shader_program, 512, NULL, info_log);
        fprintf(stderr, "ERROR: failed to link shader program: %s\n", info_log);
        return -1;
    }


    // cause we already attach shader into program, we can the delete the shader
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // use the program
        glUseProgram(shader_program);

        // bind the vao, (vao stores our vertices information vbo, ebo) so we don't need to bind the vbo, or ebo
        glBindVertexArray(VAO);

        // draw
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // unbind the vao
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}