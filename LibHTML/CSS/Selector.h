#pragma once
#include <string>
#include <utility>
#include <vector>

class Selector {
public:
    struct Component {
        enum class Type { Invalid, TagName, Id, Class };
        Type type = Type::Invalid;
        std::string value;
    };

    Selector() = default;
    explicit Selector(std::vector<Component> components)
        : m_components(std::move(components))
    {
    }

    const std::vector<Component>& components() const { return m_components; }

private:
    std::vector<Component> m_components;
};
