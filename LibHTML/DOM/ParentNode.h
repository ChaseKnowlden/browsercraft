#pragma once
#include <LibHTML/DOM/Node.h>
#include <memory>
#include <stdexcept>
#include <vector>

class ParentNode : public Node {
public:
    Node* first_child() { return m_children.empty() ? nullptr : m_children.front().get(); }
    Node* last_child() { return m_children.empty() ? nullptr : m_children.back().get(); }
    const Node* first_child() const { return m_children.empty() ? nullptr : m_children.front().get(); }
    const Node* last_child() const { return m_children.empty() ? nullptr : m_children.back().get(); }

    Node& append_child(std::unique_ptr<Node> child)
    {
        if (!child || child->is_document())
            throw std::invalid_argument("Expected an element or text node");

        auto* previous = last_child();
        m_children.push_back(std::move(child));
        auto& added = *m_children.back();
        added.m_parent = this;
        added.m_previous = previous;
        if (previous)
            previous->m_next = &added;
        return added;
    }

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

private:
    friend class Element;
    friend class Document;
    explicit ParentNode(NodeType type) : Node(type) {}
    std::vector<std::unique_ptr<Node>> m_children;
};
