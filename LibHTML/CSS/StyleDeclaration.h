#pragma once
#include <LibHTML/CSS/StyleValue.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

class StyleDeclaration {
public:
    static std::shared_ptr<StyleDeclaration> create(std::string name, std::shared_ptr<StyleValue> value)
    {
        return std::make_shared<StyleDeclaration>(std::move(name), std::move(value));
    }

    StyleDeclaration(std::string name, std::shared_ptr<StyleValue> value)
        : m_property_name(std::move(name))
        , m_value(std::move(value))
    {
        if (!m_value)
            throw std::invalid_argument("CSS declaration requires a value");
    }

    const std::string& property_name() const { return m_property_name; }
    const StyleValue& value() const { return *m_value; }

private:
    std::string m_property_name;
    const std::shared_ptr<StyleValue> m_value;
};
