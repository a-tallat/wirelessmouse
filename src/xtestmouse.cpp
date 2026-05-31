#include "xtestmouse.h"
#include <unistd.h>

namespace XTestMouse
{

    XTestMouse::XTestMouse()
    {
        m_display = XOpenDisplay(nullptr);
        if (!m_display)
            throw std::runtime_error("Failed to open X display");

        m_screen = DefaultScreen(m_display);
        m_width = DisplayWidth(m_display, m_screen);
        m_height = DisplayHeight(m_display, m_screen);
    }

    XTestMouse::~XTestMouse()
    {
        close_display();
    }

    XTestMouse::XTestMouse(XTestMouse &&other) noexcept
        : m_display(other.m_display),
          m_screen(other.m_screen),
          m_width(other.m_width),
          m_height(other.m_height)
    {
        other.m_display = nullptr;
    }

    XTestMouse &XTestMouse::operator=(XTestMouse &&other) noexcept
    {
        if (this != &other)
        {
            close_display();
            m_display = other.m_display;
            m_screen = other.m_screen;
            m_width = other.m_width;
            m_height = other.m_height;
            other.m_display = nullptr;
        }
        return *this;
    }

    void XTestMouse::close_display()
    {
        if (m_display)
        {
            XCloseDisplay(m_display);
            m_display = nullptr;
        }
    }

    void XTestMouse::flush()
    {
        XFlush(m_display);
    }

    void XTestMouse::move(float nx, float ny)
    {

        int dx = (int)(nx * m_width);
        int dy = (int)(ny * m_height);

        if (dx < 0)
            dx = 0;
        if (dy < 0)
            dy = 0;
        if (dx > m_width)
            dx = m_width;
        if (dy > m_height)
            dy = m_height;

        XWarpPointer(m_display, None, DefaultRootWindow(m_display),
                     0, 0, 0, 0,
                     dx, dy);

        flush();
    }

    void XTestMouse::r_click()
    {
        XTestFakeButtonEvent(m_display, 3, True, CurrentTime);
        XTestFakeButtonEvent(m_display, 3, False, CurrentTime);
        flush();
    }

    void XTestMouse::l_click()
    {
        XTestFakeButtonEvent(m_display, 1, True, CurrentTime);
        XTestFakeButtonEvent(m_display, 1, False, CurrentTime);
        flush();
    }

    void XTestMouse::handle_double_click()
    {
        l_click();
        usleep(1000);
        l_click();
    }

}