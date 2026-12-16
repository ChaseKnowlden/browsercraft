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

void append_declaration(std::string_view text, StyleRule::Declarations& declarations)
{
    skip_spaces(text);
    auto name = text.substr(0, text.find_first_of(": \t\r\n\f"));
    text.remove_prefix(name.size());
    skip_spaces(text);
    if (name.empty() || text.empty() || text.front() != ':')
        return;
    text.remove_prefix(1);
    skip_spaces(text);
    if (text.empty())
        return;
    auto value = text.substr(0, text.find_last_not_of(" \t\r\n\f") + 1);
    declarations.push_back(StyleDeclaration::create(std::string(name), StyleValue::parse(value)));
}

bool parse_declarations(std::string_view& input, StyleRule::Declarations& declarations)
{
    std::string buffer;
    size_t depth = 1;
    size_t parentheses = 0;
    char quote = 0;
    while (!input.empty()) {
        char ch = input.front();
        input.remove_prefix(1);
        if (ch == '\\' && !input.empty()) {
            buffer += ch;
            ch = input.front();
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
            ch = ' ';
        } else if (ch == '(') {
            ++parentheses;
        } else if (ch == ')' && parentheses) {
            --parentheses;
        } else if (ch == ';' && depth == 1 && !parentheses) {
            append_declaration(buffer, declarations);
            buffer.clear();
            continue;
        } else if (ch == '{') {
            ++depth;
        } else if (ch == '}' && --depth == 0) {
            append_declaration(buffer, declarations);
            return true;
        }
        buffer += ch;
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
        StyleRule::Declarations declarations;
        if (!parse_declarations(css, declarations))
            break;
        if (!selectors.empty())
            rules.push_back(StyleRule::create(std::move(selectors), std::move(declarations)));
    }
    return StyleSheet::create(std::move(rules));
}
