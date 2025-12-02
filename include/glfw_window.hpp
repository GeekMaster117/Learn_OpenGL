#ifndef GLFW_WINDOW_HPP
#define GLFW_WINDOW_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <map>
#include <utility>

#include "window.hpp"

class GLFWWindow: public Window
{
    private:
        GLFWwindow* window;
        static void resize_callback_wrapper(GLFWwindow* window, int width, int height);

        std::map<std::pair<Window::KeyEvent, int>, void (*)()> keyevent_callbacks;
        static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    public:
        GLFWWindow(int width, int height, const char* title);
        ~GLFWWindow();

        void set_main_loop(void (*render_callback)()) override;

        void add_keyevent_callback(Window::KeyEvent event, char key, void (*callback)()) override;
};

#endif