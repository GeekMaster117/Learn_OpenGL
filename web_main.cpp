#include "dependencies/webgl_dependencies.hpp"

#include "window/window.hpp"
#include "window/backends/emscripten_window.hpp"

#include "key/key.hpp"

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
    Window* window = new EmscriptenWindow();
    window -> set_resize_callback(resize);
    window -> set_render_callback(render);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, Key::KEY_R, setBackgroundRed);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, Key::KEY_G, setBackgroundGreen);
    window -> add_keyevent_callback(Window::KeyEvent::KeyDown, Key::KEY_B, setBackgroundBlue);

    window -> set_main_loop();

    return 0;
}