#include <LibHTML/Parser/HTMLParser.h>
#include <LibHTML/DOM/Element.h>
#include <LibHTML/DOM/Text.h>

namespace {
using namespace std::literals;
constexpr auto spaces = " \t\n\r\f"sv;

bool is_letter(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool starts_markup(std::string_view s)
{
    if (s.size() < 2 || s.front() != '<')
        return false;
    char c = s[1];
    return is_letter(c) || c == '!' || c == '?' || c == '/';
}

bool is_void(std::string_view tag)
{
    for (auto name : { "area", "base", "br", "col", "embed", "hr", "img",
                       "input", "link", "meta", "param", "source", "track", "wbr" })
        if (tag == name)
            return true;
    return false;
}

class Reader {
public:
    std::string_view input;

    bool consume(std::string_view token)
    {
        if (input.substr(0, token.size()) != token)
            return false;
        input.remove_prefix(token.size());
        return true;
    }

    std::string_view take(size_t count)
    {
        auto part = input.substr(0, count);
        input.remove_prefix(part.size());
        return part;
    }

    void skip_spaces() { take(input.find_first_not_of(spaces)); }

    std::string attribute_name()
    {
        constexpr auto valid = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"sv;
        if (input.empty() || !is_letter(input.front()))
            return {};
        return name(input.find_first_not_of(valid));
    }

    std::string tag_name() { return name(input.find_first_of(" \t\n\r\f/>=")); }

    std::string name(size_t length)
    {
        std::string result(take(length));
        for (char& ch : result)
            if (ch >= 'A' && ch <= 'Z')
                ch += 'a' - 'A';
        return result;
    }

    std::string value()
    {
        skip_spaces();
        if (!input.empty() && (input.front() == '"' || input.front() == '\'')) {
            char quote = take(1).front();
            auto content = take(input.find(quote));
            take(1);
            return std::string(content);
        }
        return std::string(take(input.find_first_of(" \t\n\r\f>")));
    }

    void skip_through(std::string_view end)
    {
        take(input.find(end));
        consume(end);
    }
};
}

std::unique_ptr<Document> parse_html(std::string_view html)
{
    Reader reader { html };
    auto& input = reader.input;
    auto document = std::make_unique<Document>();
    ParentNode* current = document.get();
    size_t depth = 0;

    while (!input.empty()) {
        if (reader.consume("<!--")) {
            reader.skip_through("-->");
        } else if (reader.consume("<!") || reader.consume("<?")) {
            reader.skip_through(">");
        } else if (reader.consume("</")) {
            auto tag = reader.tag_name();
            reader.skip_through(">");
            // Ignore unmatched closing tags. Close intervening elements on a match.
            for (auto* p = current; p->is_element(); p = p->parent()) {
                if (static_cast<Element*>(p)->tag_name() == tag) {
                    do {
                        current = current->parent();
                        --depth;
                    } while (current != p->parent());
                    break;
                }
            }
        } else if (starts_markup(input)) {
            reader.take(1);
            auto tag = reader.tag_name();
            std::vector<Attribute> attributes;
            reader.skip_spaces();
            while (!input.empty() && input.front() != '>' && input.substr(0, 2) != "/>") {
                auto key = reader.attribute_name();
                if (key.empty()) {
                    reader.take(1);
                } else {
                    reader.skip_spaces();
                    attributes.emplace_back(std::move(key), reader.consume("=") ? reader.value() : "");
                }
                reader.skip_spaces();
            }
            bool closed = reader.consume("/>");
            if (!closed)
                reader.consume(">");
            auto& node = current->append_child(std::make_unique<Element>(tag, std::move(attributes)));
            if (!closed && !is_void(tag)) {
                if (++depth > 256)
                    throw std::length_error("HTML nesting exceeds 256 elements");
                current = static_cast<Element*>(&node);
            }
        } else {
            auto end = input.find('<', 1);
            while (end != input.npos && !starts_markup(input.substr(end)))
                end = input.find('<', end + 1);
            auto data = reader.take(end);
            current->append_child(std::make_unique<Text>(std::string(data)));
        }
    }
    return document;
}
