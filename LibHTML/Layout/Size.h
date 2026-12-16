#pragma once

class Size {
public:
    constexpr Size() = default;
    constexpr Size(int width, int height) : m_width(width), m_height(height) {}

    constexpr int width() const { return m_width; }
    constexpr int height() const { return m_height; }
    void set_width(int width) { m_width = width; }
    void set_height(int height) { m_height = height; }

private:
    int m_width = 0;
    int m_height = 0;
};
