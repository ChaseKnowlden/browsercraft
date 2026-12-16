#pragma once
#include <LibHTML/CSS/StyleSheet.h>
#include <memory>
#include <string_view>

extern const char default_stylesheet_source[];
std::shared_ptr<StyleSheet> parse_css(std::string_view css);
