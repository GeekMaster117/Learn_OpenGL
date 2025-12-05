#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <string>

class Window
{
    private:
        void (*resize_callback)(int width, int height);
        void (*render_callback)();
    
    public:
        enum class KeyEvent
        {
            KeyDown,
            KeyUp
        };

        Window();

        void set_render_callback(void (*callback)());
        void call_render_callback();

        void set_resize_callback(void (*callback)(int width, int height));
        bool call_resize_callback(int width, int height);

        virtual double get_delta_time();

        virtual void set_main_loop();

        virtual void add_keyevent_callback(Window::KeyEvent event, char key, void (*callback)());
};

#endif