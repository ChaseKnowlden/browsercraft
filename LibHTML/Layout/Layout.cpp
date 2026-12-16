#include <LibHTML/Layout/LayoutBlock.h>
#include <LibHTML/Layout/LayoutDocument.h>
#include <LibHTML/Layout/LayoutInline.h>
#include <LibHTML/Layout/LayoutText.h>
#include <cassert>

const std::string& LayoutText::text() const
{
    static const std::string space = " ";
    const auto& data = node().data();
    return data.find_first_not_of(" \t\n\r\f\v") == std::string::npos ? space : data;
}

void LayoutText::compute_runs()
{
    // Text measurement and line breaking are not implemented yet.
}

void LayoutText::layout()
{
    assert(!has_children());
    compute_runs();
}

void LayoutBlock::layout()
{
    LayoutNode::layout();
}

void LayoutDocument::layout()
{
    rect().set_width(style().size().width());
    LayoutNode::layout();
}

void LayoutNode::layout()
{
    for_each_child([](LayoutNode& child) { child.layout(); });
}

void LayoutNode::append_child(LayoutNode& child)
{
    child.m_parent_node = this;
    child.m_previous_sibling = m_last_child;
    if (m_last_child)
        m_last_child->m_next_sibling = &child;
    else
        m_first_child = &child;
    m_last_child = &child;
}

std::unique_ptr<LayoutNode> Document::create_layout_node()
{
    return std::make_unique<LayoutDocument>(*this);
}

std::unique_ptr<LayoutNode> Element::create_layout_node()
{
    if (m_name == "html" || m_name == "body" || m_name == "h1" || m_name == "p")
        return std::make_unique<LayoutBlock>(*this);
    if (m_name == "b")
        return std::make_unique<LayoutInline>(*this);
    return nullptr;
}

std::unique_ptr<LayoutNode> Text::create_layout_node()
{
    return std::make_unique<LayoutText>(*this);
}

void Document::build_layout_tree()
{
    build_layout_subtree(*this, nullptr);
}

void Document::build_layout_subtree(Node& node, LayoutNode* parent)
{
    node.m_layout = node.create_layout_node();
    auto* layout = node.layout_node();
    if (layout && parent)
        parent->append_child(*layout);

    // Only direct DOM parents participate. Unsupported tags break the link.
    if (node.is_parent_node()) {
        static_cast<ParentNode&>(node).for_each_child([layout](Node& child) {
            build_layout_subtree(child, layout);
        });
    }
}
