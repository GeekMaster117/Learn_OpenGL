#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "enums/key/key.hpp"

class Window
{
    private:
        void (*resize_callback)(int width, int height);
        void (*render_callback)();

    protected:
        void call_render_callback() const;

        bool call_resize_callback(const int width, const int height) const;

        bool stopLoopFlag = false;
    
    public:
        enum class KeyEvent
        {
            KeyDown,
            KeyUp
        };

        Window();
        virtual void closeWindow();

        void set_render_callback(void (*callback)());

        void set_resize_callback(void (*callback)(int width, int height));

        virtual double get_delta_time();

        virtual void set_main_loop();
        void stopLoop();

        virtual void add_keyevent_callback(Window::KeyEvent event, Key key, void (*callback)());
};

#endif