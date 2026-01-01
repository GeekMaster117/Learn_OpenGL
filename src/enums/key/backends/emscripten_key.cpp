#include "enums/key/backends/emscripten_key.hpp"

#include "dependencies/webgl_dependencies.hpp"

int getEmscriptenKey(const Key key)
{
    switch (key)
    {
        case Key::KEY_W:
            return DOM_VK_W;
        case Key::KEY_A:
            return DOM_VK_A;
        case Key::KEY_S:
            return DOM_VK_S;
        case Key::KEY_D:
            return DOM_VK_D;
        case Key::KEY_ESCAPE:
            return DOM_VK_ESCAPE;
        case Key::KEY_R:
            return DOM_VK_R;
        case Key::KEY_G:
            return DOM_VK_G;
        case Key::KEY_B:
            return DOM_VK_B;
        default:
            return 0;
    }
}