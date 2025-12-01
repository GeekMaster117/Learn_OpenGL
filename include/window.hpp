#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <string>

class Window
{
    private:
        void (*resize_callback)(int width, int height);
    
    public:
        enum class KeyEvent
        {
            KeyDown,
            KeyUp
        };

        Window();

        void set_resize_callback(void (*callback)(int width, int height));
        bool call_resize_callback(int width, int height);

        virtual void set_main_loop(void (*render_callback)());

        virtual void add_keyevent_callback(Window::KeyEvent event, char key, void (*callback)());
};

#endif