#ifndef EMSCRIPTEN_WINDOW_HPP
#define EMSCRIPTEN_WINDOW_HPP

#include <emscripten/emscripten.h>
#include <emscripten/html5.h>

#include <map>
#include <utility>

#include "window/window.hpp"

class EmscriptenWindow: public Window
{
    private:
        EMSCRIPTEN_WEBGL_CONTEXT_HANDLE context;

        static void render_callback_wrapper(void* userData);

        static bool resize_callback_wrapper(int eventType, const EmscriptenUiEvent* uiEvent, void* userData);

        std::map<std::pair<Window::KeyEvent, char>, void (*)()> keyevent_callbacks;
        static bool keydown_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);
        static bool keyup_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);

        double last_frame_time = 0.0f;
    public:
        EmscriptenWindow();

        void closeWindow() override;

        double get_delta_time() override;

        void set_main_loop() override;

        void add_keyevent_callback(Window::KeyEvent event, char key, void (*callback)()) override;
};

#endif