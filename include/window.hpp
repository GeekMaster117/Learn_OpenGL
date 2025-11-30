#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <string>

class Window
{
    private:
        static void (*resize_callback)(int width, int height);
    
    public:
        enum class KeyEvent
        {
            KeyDown,
            KeyUp
        };

        virtual ~Window();

        static void set_resize_callback(void (*callback)(int width, int height));
        static bool call_resize_callback(int width, int height);

        virtual void set_main_loop(void (*render_callback)());

        virtual void add_keyevent_callback(Window::KeyEvent event, const std::string& key, void (*callback)());
};

#endif