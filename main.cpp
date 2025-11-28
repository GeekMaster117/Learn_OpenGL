#include <GLES2/gl2.h>
#include "include/window.hpp"

void render()
{
    glClearColor(0.1f, 1.0f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

int main() {
    Window* window = new Window(Window::WindowType::WebGL);
    window -> set_main_loop(render);

    return 0;
}