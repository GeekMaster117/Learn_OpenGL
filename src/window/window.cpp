#include "window/window.hpp"

#include <stdexcept>

Window::Window() : resize_callback(nullptr), render_callback(nullptr) {}

void Window::closeWindow() {}

void Window::set_render_callback(void (*callback)())
{
    this -> render_callback = callback;
}

void Window::call_render_callback()
{
    if (this -> render_callback == nullptr)
        throw std::runtime_error("Render callback not set");

    this -> render_callback();
}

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

double Window::get_delta_time() {return 0.0;}

void Window::set_main_loop() {}

void Window::stopLoop()
{
    this -> stopLoopFlag = true;
}

void Window::add_keyevent_callback(Window::KeyEvent event, char key, void (*callback)()) {}