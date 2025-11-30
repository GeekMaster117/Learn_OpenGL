#ifndef EMSCRIPTEN_WINDOW_HPP
#define EMSCRIPTEN_WINDOW_HPP

#include <emscripten/html5.h>

#include <map>
#include <utility>
#include <string>

#include "window.hpp"

class EmscriptenWindow: public Window
{
    private:
        EMSCRIPTEN_WEBGL_CONTEXT_HANDLE context;
        static bool resize_callback_wrapper(int eventType, const EmscriptenUiEvent* uiEvent, void* userData);

        std::map<std::pair<Window::KeyEvent, std::string>, void (*)()> keyevent_callbacks;
        static bool keydown_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);
        static bool keyup_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);
    public:
        EmscriptenWindow();

        void set_main_loop(void (*render_callback)()) override;

        void add_keyevent_callback(Window::KeyEvent event, const std::string& key, void (*callback)()) override;
};

#endif