#pragma once

class Point {
public:
    constexpr Point() = default;
    constexpr Point(int x, int y) : m_x(x), m_y(y) {}

    constexpr int x() const { return m_x; }
    constexpr int y() const { return m_y; }

private:
    int m_x = 0;
    int m_y = 0;
};
