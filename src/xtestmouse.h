#pragma once
#include <X11/Xlib.h>
#include <X11/extensions/XTest.h>
#include <stdexcept>

namespace XTestMouse
{
    class XTestMouse
    {
        Display *m_display = nullptr;
        int m_screen;
        int m_width;
        int m_height;

    public:
        XTestMouse();
        ~XTestMouse();

        XTestMouse(const XTestMouse &) = delete;
        XTestMouse &operator=(const XTestMouse &) = delete;
        XTestMouse(XTestMouse &&other) noexcept;
        XTestMouse &operator=(XTestMouse &&other) noexcept;

        void move(float x, float y);
        void r_click();
        void l_click();
        void handle_double_click();

        int width() const { return m_width; }
        int height() const { return m_height; }

    private:
        void flush();
        void close_display();
    };
}