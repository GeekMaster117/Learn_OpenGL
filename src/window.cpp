#include "window.hpp"

#include <emscripten/emscripten.h>
#include <emscripten/html5.h>

#include <stdexcept>

void (*Window::resize_callback)(int width, int height) = nullptr;

Window::~Window() {}

void Window::set_resize_callback(void (*callback)(int width, int height))
{
    Window::resize_callback = callback;
}

bool Window::call_resize_callback(int width, int height)
{
    if (Window::resize_callback == nullptr)
        return false;

    Window::resize_callback(width, height);
    return true;
}

void Window::set_main_loop(void (*render_callback)()) {}

void Window::add_keyevent_callback(Window::KeyEvent event, const std::string& key, void (*callback)()) {}