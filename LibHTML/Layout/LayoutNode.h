#pragma once
#include <LibHTML/Layout/LayoutStyle.h>
#include <LibHTML/Layout/Rect.h>

class Node;

// Each DOM node owns its layout counterpart. Tree links are non-owning.
class LayoutNode {
public:
    virtual ~LayoutNode() = default;
    LayoutNode(const LayoutNode&) = delete;
    LayoutNode& operator=(const LayoutNode&) = delete;

    const Rect& rect() const { return m_rect; }
    Rect& rect() { return m_rect; }
    void set_rect(const Rect& rect) { m_rect = rect; }

    LayoutStyle& style() { return m_style; }
    const LayoutStyle& style() const { return m_style; }

    bool is_anonymous() const { return !m_node; }
    const Node* node() const { return m_node; }
    virtual const char* class_name() const { return "LayoutNode"; }
    virtual bool is_text() const { return false; }
    virtual void layout();

    LayoutNode* parent_node() { return m_parent_node; }
    const LayoutNode* parent_node() const { return m_parent_node; }
    const LayoutNode* parent_layout_node() const { return m_parent_node; }
    bool has_children() const { return m_first_child != nullptr; }
    LayoutNode* first_child() { return m_first_child; }
    const LayoutNode* first_child() const { return m_first_child; }
    LayoutNode* last_child() { return m_last_child; }
    const LayoutNode* last_child() const { return m_last_child; }
    LayoutNode* previous_sibling() { return m_previous_sibling; }
    const LayoutNode* previous_sibling() const { return m_previous_sibling; }
    LayoutNode* next_sibling() { return m_next_sibling; }
    const LayoutNode* next_sibling() const { return m_next_sibling; }

    template<class F>
    void for_each_child(F visit)
    {
        for (auto* child = first_child(); child; child = child->next_sibling())
            visit(*child);
    }

    template<class F>
    void for_each_child(F visit) const
    {
        for (auto* child = first_child(); child; child = child->next_sibling())
            visit(*child);
    }

protected:
    explicit LayoutNode(const Node* node) : m_node(node) {}

private:
    friend class Document;
    void append_child(LayoutNode&);

    const Node* m_node;
    LayoutNode* m_parent_node = nullptr;
    LayoutNode* m_first_child = nullptr;
    LayoutNode* m_last_child = nullptr;
    LayoutNode* m_previous_sibling = nullptr;
    LayoutNode* m_next_sibling = nullptr;
    LayoutStyle m_style;
    Rect m_rect;
};
