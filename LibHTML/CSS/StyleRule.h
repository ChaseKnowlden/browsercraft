#pragma once
#include <LibHTML/CSS/Selector.h>
#include <LibHTML/CSS/StyleDeclaration.h>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

class StyleRule {
public:
    using Declarations = std::vector<std::shared_ptr<StyleDeclaration>>;

    static std::shared_ptr<StyleRule> create(std::vector<Selector> selectors, Declarations declarations)
    {
        return std::shared_ptr<StyleRule>(new StyleRule(std::move(selectors), std::move(declarations)));
    }

    const std::vector<Selector>& selectors() const { return m_selectors; }
    const Declarations& declarations() const { return m_declarations; }

private:
    StyleRule(std::vector<Selector> selectors, Declarations declarations)
        : m_selectors(std::move(selectors))
        , m_declarations(std::move(declarations))
    {
        for (const auto& declaration : m_declarations)
            if (!declaration)
                throw std::invalid_argument("CSS rule contains a null declaration");
    }

    std::vector<Selector> m_selectors;
    Declarations m_declarations;
};
