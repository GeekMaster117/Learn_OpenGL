// #include <GLES2/gl2.h> // WebGL functions
#include <glad.h> // OpenGL functions

#include "include/window.hpp"

// #include "include/emscripten_window.hpp" // Emscripten window
#include "include/glfw_window.hpp" // GLFW window

void render()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void resize(int width, int height)
{
    glViewport(0, 0, width, height);
}

void setBackgroundRed()
{
    glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
}

void setBackgroundGreen()
{
    glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
}

void setBackgroundBlue()
{
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
}

int main() {
    Window* window = new GLFWWindow(800, 600, "Learn OpenGL");
    window -> set_resize_callback(resize);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, 'R', setBackgroundRed);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, 'G', setBackgroundGreen);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, 'B', setBackgroundBlue);

    window -> set_main_loop(render);

    return 0;
}