#include "window/backends/glfw_window.hpp"

#include "enums/key/backends/glfw_key.hpp"

#include <iostream>
#include <stdexcept>

void GLFWWindow::resize_callback_wrapper(GLFWwindow* window, int width, int height)
{   
    const GLFWWindow* self = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
    self -> call_resize_callback(width, height);
}

unsigned int GLFWWindow::makeKeyeventCallbacksKey(Window::KeyEvent event, int keycode)
{
    return (static_cast<unsigned int>(event) << 16) | static_cast<unsigned int>(keycode);
}

void GLFWWindow::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    Window::KeyEvent event_type;
    if (action == GLFW_PRESS)
        event_type = Window::KeyEvent::KeyDown;
    else if (action == GLFW_RELEASE)
        event_type = Window::KeyEvent::KeyUp;
    else
        return;

    GLFWWindow* self = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));

    const unsigned int callbacksKey = GLFWWindow::makeKeyeventCallbacksKey(event_type, key);
    if (self -> keyevent_callbacks.find(callbacksKey) != self -> keyevent_callbacks.end())
        self -> keyevent_callbacks[callbacksKey]();
}

GLFWWindow::GLFWWindow(const int width, const int height, const char* title)
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        throw std::runtime_error("GLFW Initialization Failed");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    this -> window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (this -> window == NULL)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        throw std::runtime_error("GLFW Window Creation Failed");
    }
    glfwMakeContextCurrent(this -> window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        throw std::runtime_error("GLAD Initialization Failed");
    }

    glfwSetInputMode(this -> window, GLFW_LOCK_KEY_MODS, GLFW_TRUE);

    glfwSetWindowUserPointer(this->window, this);
    glfwSetFramebufferSizeCallback(this -> window, GLFWWindow::resize_callback_wrapper);

    glfwSetKeyCallback(this -> window, GLFWWindow::key_callback);
}

void GLFWWindow::terminate()
{
    glfwTerminate();
}

void GLFWWindow::closeWindow()
{
    glfwDestroyWindow(this -> window);
}

double GLFWWindow::get_delta_time()
{
    double current_time = glfwGetTime();
    double delta_time = current_time - this -> last_frame_time;
    this -> last_frame_time = current_time;
    return delta_time;
}

void GLFWWindow::set_main_loop()
{
    while (!this -> stopLoopFlag)
    {
        this -> call_render_callback();

        glfwSwapBuffers(this -> window);
        glfwPollEvents();
    }

    this -> stopLoopFlag = false;
}

void GLFWWindow::add_keyevent_callback(Window::KeyEvent event, Key key, void (*callback)())
{
    this -> keyevent_callbacks[GLFWWindow::makeKeyeventCallbacksKey(event, getGLFWKey(key))] = callback;
}