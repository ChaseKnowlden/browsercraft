#pragma once
#include <memory>
#include <string>
#include <string_view>

class StyleValue {
public:
    enum Type { Invalid, Inherit, Initial, Primitive };
    static std::shared_ptr<StyleValue> parse(std::string_view);

    virtual ~StyleValue() = default;
    Type type() const { return m_type; }

protected:
    explicit StyleValue(Type type) : m_type(type) {}

private:
    Type m_type;
};

class PrimitiveStyleValue : public StyleValue {
public:
    explicit PrimitiveStyleValue(std::string_view value)
        : StyleValue(Primitive)
        , m_string(value)
    {
    }

    const std::string& to_string() const { return m_string; }

private:
    std::string m_string;
};

inline std::shared_ptr<StyleValue> StyleValue::parse(std::string_view value)
{
    return std::make_shared<PrimitiveStyleValue>(value);
}
