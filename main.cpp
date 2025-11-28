#include <GLES2/gl2.h>
#include "include/window.hpp"

void render()
{
    glClear(GL_COLOR_BUFFER_BIT);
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
    Window* window = new Window(Window::WindowType::WebGL);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    window -> add_keyevent_listener(Window::KeyEvent::KeyDown, "r", setBackgroundRed);
    window -> add_keyevent_listener(Window::KeyEvent::KeyDown, "g", setBackgroundGreen);
    window -> add_keyevent_listener(Window::KeyEvent::KeyDown, "b", setBackgroundBlue);

    window -> set_main_loop(render);

    return 0;
}