#pragma once
#include <cstdint>

class Color {
public:
    constexpr Color() = default;
    constexpr Color(std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha = 255)
        : m_value((std::uint32_t(alpha) << 24) | (red << 16) | (green << 8) | blue)
    {
    }

    constexpr std::uint32_t value() const { return m_value; }
    constexpr std::uint8_t red() const { return (m_value >> 16) & 0xff; }
    constexpr std::uint8_t green() const { return (m_value >> 8) & 0xff; }
    constexpr std::uint8_t blue() const { return m_value & 0xff; }
    constexpr std::uint8_t alpha() const { return m_value >> 24; }

private:
    std::uint32_t m_value = 0;
};
