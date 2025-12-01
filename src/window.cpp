#include "window.hpp"

#include <stdexcept>

Window::Window() : resize_callback(nullptr) {}

void Window::set_resize_callback(void (*callback)(int width, int height))
{
    this -> resize_callback = callback;
}

bool Window::call_resize_callback(int width, int height)
{
    if (this -> resize_callback == nullptr)
        return false;

    this -> resize_callback(width, height);
    return true;
}

void Window::set_main_loop(void (*render_callback)()) {}

void Window::add_keyevent_callback(Window::KeyEvent event, char key, void (*callback)()) {}