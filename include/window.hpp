#include <emscripten/html5.h>

class Window
{
    public:
        enum class WindowType
        {
            WebGL,
            OpenGL
        };

    private:
        EMSCRIPTEN_WEBGL_CONTEXT_HANDLE context;
        Window::WindowType type;

        static bool canvas_resize_callback(int eventType, const EmscriptenUiEvent* uiEvent, void* userData);

    public:
        Window(Window::WindowType type);

        void set_main_loop(void (*render_callback)());
};