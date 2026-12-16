#include <LibHTML/Parser/CSSParser.h>

std::shared_ptr<StyleSheet> parse_css(std::string_view)
{
    // CSS tokenization and rule parsing are not implemented yet.
    return StyleSheet::create({});
}
