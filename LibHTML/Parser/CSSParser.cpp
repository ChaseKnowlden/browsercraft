#include <LibHTML/Parser/CSSParser.h>

namespace {
using namespace std::literals;

void skip_spaces(std::string_view& input)
{
    while (!input.empty() && " \t\r\n\f"sv.find(input.front()) != input.npos)
        input.remove_prefix(1);
}

std::vector<Selector> parse_selectors(std::string_view input)
{
    using Type = Selector::Component::Type;
    constexpr auto valid = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_"sv;
    std::vector<Selector> selectors;
    for (;;) {
        skip_spaces(input);
        std::vector<Selector::Component> components;
        while (!input.empty()) {
            auto type = Type::TagName;
            if (input.front() == '.' || input.front() == '#') {
                type = input.front() == '.' ? Type::Class : Type::Id;
                input.remove_prefix(1);
            } else if (!components.empty()) {
                break;
            }
            auto name = input.substr(0, input.find_first_not_of(valid));
            if (name.empty())
                return {};
            components.push_back({ type, std::string(name) });
            input.remove_prefix(name.size());
        }
        if (components.empty())
            return {};
        selectors.emplace_back(std::move(components));
        skip_spaces(input);
        if (input.empty())
            return selectors;
        if (input.front() != ',')
            return {};
        input.remove_prefix(1);
    }
}

// Find the end of a block without treating quoted or commented braces as delimiters.
bool skip_declarations(std::string_view& input)
{
    size_t depth = 1;
    char quote = 0;
    while (!input.empty()) {
        char ch = input.front();
        input.remove_prefix(1);
        if (ch == '\\' && !input.empty()) {
            input.remove_prefix(1);
        } else if (quote) {
            if (ch == quote)
                quote = 0;
        } else if (ch == '"' || ch == '\'') {
            quote = ch;
        } else if (ch == '/' && !input.empty() && input.front() == '*') {
            auto end = input.find("*/", 1);
            if (end == input.npos)
                return false;
            input.remove_prefix(end + 2);
        } else if (ch == '{') {
            ++depth;
        } else if (ch == '}' && --depth == 0) {
            return true;
        }
    }
    return false;
}
}

std::shared_ptr<StyleSheet> parse_css(std::string_view css)
{
    StyleSheet::Rules rules;
    while (!css.empty()) {
        skip_spaces(css);
        if (css.substr(0, 2) == "/*") {
            auto end = css.find("*/", 2);
            if (end == css.npos)
                break;
            css.remove_prefix(end + 2);
            continue;
        }
        auto open = css.find('{');
        if (open == css.npos)
            break;
        auto selectors = parse_selectors(css.substr(0, open));
        css.remove_prefix(open + 1);
        if (!skip_declarations(css))
            break;
        if (!selectors.empty())
            rules.push_back(StyleRule::create(std::move(selectors), {}));
    }
    return StyleSheet::create(std::move(rules));
}
