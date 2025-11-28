#include <emscripten/html5.h>

#include <map>
#include <utility>
#include <string>

class Window
{
    public:
        enum class WindowType
        {
            WebGL,
            OpenGL
        };

        enum class KeyEvent
        {
            KeyDown,
            KeyUp
        };

    private:
        EMSCRIPTEN_WEBGL_CONTEXT_HANDLE context;
        Window::WindowType type;

        static bool canvas_resize_callback(int eventType, const EmscriptenUiEvent* uiEvent, void* userData);

        std::map<std::pair<Window::KeyEvent, std::string>, void (*)()> keyevent_listeners;
        static EM_BOOL keydown_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);
        static EM_BOOL keyup_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);

    public:
        Window(Window::WindowType type);

        void set_main_loop(void (*render_callback)());

        void add_keyevent_listener(Window::KeyEvent event, const std::string& key, void (*callback)());
};