#ifndef GLFW_WINDOW_HPP
#define GLFW_WINDOW_HPP

#include "window/window.hpp"

#include "dependencies/opengl_dependencies.hpp"

#include <unordered_map>

class GLFWWindow: public Window
{
    private:
        GLFWwindow* window;
        static void resize_callback_wrapper(GLFWwindow* window, int width, int height);

        static unsigned int makeKeyeventCallbacksKey(Window::KeyEvent event, int keycode);
        std::unordered_map<unsigned int, void (*)()> keyevent_callbacks;
        static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

        double last_frame_time = 0.0f;

    public:
        GLFWWindow(const int width, const int height, const char* title);

        static void terminate();

        void closeWindow() override;

        double get_delta_time() override;

        void set_main_loop() override;

        void add_keyevent_callback(Window::KeyEvent event, Key key, void (*callback)()) override;
};

#endif