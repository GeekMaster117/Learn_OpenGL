#ifndef EMSCRIPTEN_WINDOW_HPP
#define EMSCRIPTEN_WINDOW_HPP

#include "window/window.hpp"

#include "dependencies/webgl_dependencies.hpp"

#include <unordered_map>

class EmscriptenWindow: public Window
{
    private:
        EMSCRIPTEN_WEBGL_CONTEXT_HANDLE context;

        bool firstRender = true;
        static void render_callback_wrapper(void* userData);

        static void resizeCurrentContextCanvas(int* frameBufferWidth, int* frameBufferHeight);
        static bool resize_callback_wrapper(int eventType, const EmscriptenUiEvent* uiEvent, void* userData);

        static unsigned int makeKeyeventCallbacksKey(Window::KeyEvent event, int keycode);
        std::unordered_map<unsigned int, void (*)()> keyevent_callbacks;
        static bool keydown_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);
        static bool keyup_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData);

        double last_frame_time = 0.0f;
    public:
        EmscriptenWindow();

        void closeWindow() override;

        double get_delta_time() override;

        void set_main_loop() override;

        void add_keyevent_callback(Window::KeyEvent event, Key key, void (*callback)()) override;
};

#endif