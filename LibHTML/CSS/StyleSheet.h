#pragma once
#include <LibHTML/CSS/StyleRule.h>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

class StyleSheet {
public:
    using Rules = std::vector<std::shared_ptr<StyleRule>>;

    static std::shared_ptr<StyleSheet> create(Rules rules)
    {
        return std::shared_ptr<StyleSheet>(new StyleSheet(std::move(rules)));
    }

    const Rules& rules() const { return m_rules; }

private:
    explicit StyleSheet(Rules rules)
        : m_rules(std::move(rules))
    {
        for (const auto& rule : m_rules)
            if (!rule)
                throw std::invalid_argument("CSS stylesheet contains a null rule");
    }

    Rules m_rules;
};
