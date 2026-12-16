#include "Dump.h"
#include <LibHTML/CSS/StyleSheet.h>
#include <LibHTML/DOM/Element.h>
#include <LibHTML/Layout/LayoutText.h>
#include <LibHTML/DOM/Text.h>
#include <iomanip>
#include <string_view>

static void dump(const Node& node, std::ostream& out, size_t depth)
{
    out << std::string(depth * 2, ' ');
    if (node.is_text()) {
        out << std::quoted(static_cast<const Text&>(node).data()) << '\n';
        return;
    }
    if (node.is_document()) {
        out << "*Document*\n";
    } else {
        auto& element = static_cast<const Element&>(node);
        out << '<' << element.tag_name();
        element.for_each_attribute([&](const auto& name, const auto& value) {
            out << ' ' << name << '=' << value;
        });
        out << ">\n";
    }
    static_cast<const ParentNode&>(node).for_each_child([&](const Node& child) {
        dump(child, out, depth + 1);
    });
}

void dump_tree(const Node& node, std::ostream& out)
{
    dump(node, out, 0);
}

static std::string_view layout_name(const LayoutNode& layout)
{
    if (layout.is_anonymous())
        return "(anonymous)";
    const auto& node = *layout.node();
    if (node.is_text())
        return "#text";
    if (node.is_document())
        return "#document";
    if (node.is_element())
        return static_cast<const Element&>(node).tag_name();
    return "???";
}

static void dump(const LayoutNode& node, std::ostream& out, size_t depth)
{
    const auto& rect = node.rect();
    out << std::string(depth * 2, ' ') << node.class_name() << " {" << layout_name(node)
        << "} at (" << rect.x() << ',' << rect.y() << ") size "
        << rect.width() << 'x' << rect.height();
    if (node.is_text())
        out << ' ' << std::quoted(static_cast<const LayoutText&>(node).text());
    out << '\n';
    node.for_each_child([&](const LayoutNode& child) {
        dump(child, out, depth + 1);
    });
}

void dump_tree(const LayoutNode& node, std::ostream& out)
{
    dump(node, out, 0);
}

void dump_sheet(const StyleSheet& sheet, std::ostream& out)
{
    out << "StyleSheet{" << &sheet << "}: " << sheet.rules().size() << " rule(s)\n";
}
