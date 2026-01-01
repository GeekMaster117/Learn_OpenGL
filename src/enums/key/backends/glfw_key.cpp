#include "enums/key/backends/glfw_key.hpp"

#include "dependencies/opengl_dependencies.hpp"

int getGLFWKey(const Key key)
{
    switch (key)
    {
        case Key::KEY_W:
            return GLFW_KEY_W;
        case Key::KEY_A:
            return GLFW_KEY_A;
        case Key::KEY_S:
            return GLFW_KEY_S;
        case Key::KEY_D:
            return GLFW_KEY_D;
        case Key::KEY_ESCAPE:
            return GLFW_KEY_ESCAPE;
        case Key::KEY_R:
            return GLFW_KEY_R;
        case Key::KEY_G:
            return GLFW_KEY_G;
        case Key::KEY_B:
            return GLFW_KEY_B;
        default:
            return GLFW_KEY_UNKNOWN;
    }
}