#include "Dump.h"
#include <LibHTML/DOM/Element.h>
#include <LibHTML/Layout/LayoutText.h>
#include <LibHTML/DOM/Text.h>
#include <iomanip>

static void dump(const Node& node, std::ostream& out, size_t depth)
{
    out << std::string(depth * 3, ' ');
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

static void dump(const LayoutNode& node, std::ostream& out, size_t depth)
{
    out << std::string(depth * 3, ' ') << node.class_name() << '{' << &node << '}';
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
