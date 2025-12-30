#include "window/window.hpp"

#include <stdexcept>

void Window::call_render_callback() const
{
    if (this -> render_callback == nullptr)
        throw std::runtime_error("Render callback not set");

    this -> render_callback();
}

bool Window::call_resize_callback(const int width, const int height) const
{
    if (this -> resize_callback == nullptr)
        return false;

    this -> resize_callback(width, height);
    return true;
}

Window::Window() : resize_callback(nullptr), render_callback(nullptr) {}

void Window::closeWindow() {}

void Window::set_render_callback(void (*callback)())
{
    this -> render_callback = callback;
}

void Window::set_resize_callback(void (*callback)(int width, int height))
{
    this -> resize_callback = callback;
}

double Window::get_delta_time() {return 0.0;}

void Window::set_main_loop() {}

void Window::stopLoop()
{
    this -> stopLoopFlag = true;
}

void Window::add_keyevent_callback(Window::KeyEvent event, Key key, void (*callback)()) {}