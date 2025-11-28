#include "window.hpp"

#include <GLES2/gl2.h>
#include <emscripten/emscripten.h>
#include <emscripten/html5.h>

#include <stdexcept>

EM_BOOL Window::canvas_resize_callback(int eventType, const EmscriptenUiEvent* uiEvent, void* userData)
{
    glViewport(0, 0, uiEvent -> windowInnerWidth, uiEvent -> windowInnerHeight);
    return EM_TRUE;
}

EM_BOOL Window::keydown_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData)
{   
    Window* self = (Window*)(userData);

    if (self -> keyevent_listeners.find(std::make_pair(Window::KeyEvent::KeyDown, std::string(keyEvent -> key))) != self -> keyevent_listeners.end())
    {
        self -> keyevent_listeners[std::make_pair(Window::KeyEvent::KeyDown, std::string(keyEvent -> key))]();
    }

    return EM_TRUE;
}

EM_BOOL Window::keyup_handler(int eventType, const EmscriptenKeyboardEvent* keyEvent, void* userData)
{
    Window* self = (Window*)(userData);

    if (self -> keyevent_listeners.find(std::make_pair(Window::KeyEvent::KeyUp, std::string(keyEvent -> key))) != self -> keyevent_listeners.end())
    {
        self -> keyevent_listeners[std::make_pair(Window::KeyEvent::KeyUp, std::string(keyEvent -> key))]();
    }

    return EM_TRUE;
}

Window::Window(Window::WindowType type)
{
    if (type != WindowType::WebGL)
    {
        throw std::runtime_error("Only WebGL window type is supported right now.");
    }
    this -> type = type;

    EmscriptenWebGLContextAttributes attr;
    emscripten_webgl_init_context_attributes(&attr);
    attr.majorVersion = 2;
    attr.minorVersion = 2;

    this -> context = emscripten_webgl_create_context("#canvas", &attr);
    if (this -> context <= 0)
    {
        throw std::runtime_error("Failed to create WebGL context.");
    }

    emscripten_set_keydown_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, this, EM_TRUE, Window::keydown_handler);
    emscripten_set_keyup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, this, EM_TRUE, Window::keyup_handler);

    emscripten_webgl_make_context_current(this -> context);

    emscripten_set_resize_callback("#canvas", NULL, EM_FALSE, Window::canvas_resize_callback);
}

void Window::set_main_loop(void (*render_callback)())
{
    if (this -> type == Window::WindowType::WebGL)
        emscripten_set_main_loop(render_callback, 0, EM_TRUE);
}

void Window::add_keyevent_listener(Window::KeyEvent event, const std::string& key, void (*callback)())
{
    this -> keyevent_listeners[std::make_pair(event, key)] = callback;
}