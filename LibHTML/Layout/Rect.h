#pragma once

class Rect {
public:
    constexpr Rect() = default;
    constexpr Rect(int x, int y, int width, int height)
        : m_x(x)
        , m_y(y)
        , m_width(width)
        , m_height(height)
    {
    }

    constexpr int x() const { return m_x; }
    constexpr int y() const { return m_y; }
    constexpr int width() const { return m_width; }
    void set_width(int width) { m_width = width; }
    constexpr int height() const { return m_height; }

private:
    int m_x = 0;
    int m_y = 0;
    int m_width = 0;
    int m_height = 0;
};
