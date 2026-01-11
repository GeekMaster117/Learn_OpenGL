#include "window/backends/emscripten_window.hpp"

#include "enums/key/backends/emscripten_key.hpp"

#include <iostream>
#include <stdexcept>

void EmscriptenWindow::render_callback_wrapper(void* userData)
{
    EmscriptenWindow* self = (EmscriptenWindow*)(userData);

    if (self -> firstRender)
    {
        int frameBufferWidth, frameBufferHeight;
        EmscriptenWindow::resizeCurrentContextCanvas(&frameBufferWidth, &frameBufferHeight);
        self -> call_resize_callback(frameBufferWidth, frameBufferHeight);

        self -> firstRender = false;
    }

    if (self -> stopLoopFlag)
    {
        emscripten_cancel_main_loop();
        self -> stopLoopFlag = false;
    }

    self -> call_render_callback();
}

void EmscriptenWindow::resizeCurrentContextCanvas(int* frameBufferWidth, int* frameBufferHeight)
{
    const double devicePixelRatio = emscripten_get_device_pixel_ratio();

    double cssWidth, cssHeight;
    emscripten_get_element_css_size("#canvas", &cssWidth, &cssHeight);

    *frameBufferWidth = static_cast<int>(cssWidth * devicePixelRatio);
    *frameBufferHeight = static_cast<int>(cssHeight * devicePixelRatio);

    emscripten_set_canvas_element_size("#canvas", *frameBufferWidth, *frameBufferHeight);
}

bool EmscriptenWindow::resize_callback_wrapper(int eventType, const EmscriptenUiEvent* uiEvent, void* userData)
{
    const EmscriptenWindow* self = (EmscriptenWindow*)(userData);

    int *frameBufferWidth, *frameBufferHeight;
    EmscriptenWindow::resizeCurrentContextCanvas(frameBufferWidth, frameBufferHeight);

    return self -> call_resize_callback(*frameBufferWidth, *frameBufferHeight);
}

unsigned int EmscriptenWindow::makeKeyeventCallbacksKey(Window::KeyEvent event, int keycode)
{
    return (static_cast<unsigned int>(event) << 16) | static_cast<unsigned int>(keycode);
}

bool EmscriptenWindow::keydown_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData)
{   
    EmscriptenWindow* self = (EmscriptenWindow*)(userData);

    const unsigned int callbacksKey = EmscriptenWindow::makeKeyeventCallbacksKey(Window::KeyEvent::KeyDown, keyEvent -> keyCode);
    if (self -> keyevent_callbacks.find(callbacksKey) != self -> keyevent_callbacks.end())
        self -> keyevent_callbacks[callbacksKey]();

    return EM_TRUE;
}

bool EmscriptenWindow::keyup_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData)
{
    EmscriptenWindow* self = (EmscriptenWindow*)(userData);

    const unsigned int callbacksKey = EmscriptenWindow::makeKeyeventCallbacksKey(Window::KeyEvent::KeyUp, keyEvent -> keyCode);
    if (self -> keyevent_callbacks.find(callbacksKey) != self -> keyevent_callbacks.end())
        self -> keyevent_callbacks[callbacksKey]();

    return EM_TRUE;
}

EmscriptenWindow::EmscriptenWindow()
{
    EmscriptenWebGLContextAttributes attr;
    emscripten_webgl_init_context_attributes(&attr);
    attr.majorVersion = 2;
    attr.minorVersion = 2;

    this -> context = emscripten_webgl_create_context("#canvas", &attr);
    if (this -> context <= 0)
    {
        throw std::runtime_error("Failed to create WebGL context.");
    }

    emscripten_webgl_make_context_current(this -> context);

    emscripten_set_keydown_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, this, EM_TRUE, EmscriptenWindow::keydown_handler);
    emscripten_set_keyup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, this, EM_TRUE, EmscriptenWindow::keyup_handler);

    emscripten_set_resize_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, this, EM_TRUE, EmscriptenWindow::resize_callback_wrapper);
}

void EmscriptenWindow::closeWindow()
{
    emscripten_webgl_destroy_context(this -> context);
}

double EmscriptenWindow::get_delta_time()
{
    const double current_time = emscripten_get_now();
    const double delta_time = current_time - this -> last_frame_time;
    this -> last_frame_time = current_time;
    return delta_time;
}

void EmscriptenWindow::set_main_loop()
{
    emscripten_set_main_loop_arg(EmscriptenWindow::render_callback_wrapper, this, 0, EM_TRUE);
}

void EmscriptenWindow::add_keyevent_callback(Window::KeyEvent event, Key key, void (*callback)())
{
    this -> keyevent_callbacks[EmscriptenWindow::makeKeyeventCallbacksKey(event, getEmscriptenKey(key))] = callback;
}