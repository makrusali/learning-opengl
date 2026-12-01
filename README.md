# Learning Open GL

for windowing i will use glfw and glad extension for loading opengl functions.
opengl that i use will be core 3.3

and compiler that i use is clang

1. Downloading GLFW (i use pre-compiled dll version, and i will use _mt "static CRT version")
   [Download GLFW](https://www.glfw.org/download.html)

2. Generate & Downloading GLAD
   [Glad](https://glad.dav1d.de/)


## 1

1. Include for glfw and glad

```c++
#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include "stdio.h" // for printing stuff
```

2. In main make a GLFWwindow variable

```c++
GLFWwindow *window;
```

3. Init the glfw

```c++
if (!glfwInit()) {
    fprintf(stderr, "ERROR: failed to init GLFW\n");
    return -1;
}
```

4. give a hint what version, and profile of open gl that will be use

```c++
glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
```

5. create a window

```c++
int window_width = 1280;
int window_height = 720;
window = glfwCreateWindow(window_width, window_height, "Learning Opengl", NULL, NULL);
if (!window) {
    fprintf(stderr, "ERROR: failed to create window\n");
    glfwTerminate();
    return -1;
}
```

6. make context is current and tell glad to load the open gl functions

```c++
glfwMakeContextCurrent(window);
gladLoadGL();
```

7. define key callback for listening key event for the window

```c++
static void main_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
```

8. set the key callback

```c++
glfwSetKeyCallback(window, main_callback);
```

9. define while loop

```c++
while (!glfwWindowShouldClose(window)) {
    glClear(GL_COLOR_BUFFER_BIT);
    glfwSwapBuffers(window);
    glfwPollEvents();
}
```

10. destroy window and terminate

```c++
glfwDestroyWindow(window);
glfwTerminate();
```

### Full Program

```c++
#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include "stdio.h"

static void main_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

int main() {
    GLFWwindow *window;

    if (!glfwInit()) {
        fprintf(stderr, "ERROR: failed to init GLFW\n");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    int window_width = 1280;
    int window_height = 720;
    window = glfwCreateWindow(window_width, window_height, "Learning Opengl", NULL, NULL);
    if (!window) {
        fprintf(stderr, "ERROR: failed to create window\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    gladLoadGL();

    glfwSetKeyCallback(window, main_callback);

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);


        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
```