#pragma once

class StyleValue {
public:
    enum Type { Invalid, Inherit, Initial, Primitive };

    virtual ~StyleValue() = default;
    Type type() const { return m_type; }

protected:
    explicit StyleValue(Type type) : m_type(type) {}

private:
    Type m_type;
};
