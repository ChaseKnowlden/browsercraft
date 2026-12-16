#pragma once
#include <LibHTML/Layout/LayoutNode.h>
#include <memory>

enum class NodeType : unsigned {
    INVALID = 0,
    ELEMENT_NODE = 1,
    TEXT_NODE = 3,
    DOCUMENT_NODE = 9,
};

class ParentNode;

class Node {
public:
    virtual ~Node() = default;
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;

    NodeType type() const { return m_type; }
    bool is_element() const { return type() == NodeType::ELEMENT_NODE; }
    bool is_text() const { return type() == NodeType::TEXT_NODE; }
    bool is_document() const { return type() == NodeType::DOCUMENT_NODE; }
    bool is_parent_node() const { return is_document() || is_element(); }

    ParentNode* parent() { return m_parent; }
    const ParentNode* parent() const { return m_parent; }
    ParentNode* parent_node() { return m_parent; }
    const ParentNode* parent_node() const { return m_parent; }
    Node* next_sibling() { return m_next; }
    const Node* next_sibling() const { return m_next; }
    Node* previous_sibling() { return m_previous; }
    const Node* previous_sibling() const { return m_previous; }

    virtual std::unique_ptr<LayoutNode> create_layout_node() = 0;
    LayoutNode* layout_node() { return m_layout.get(); }
    const LayoutNode* layout_node() const { return m_layout.get(); }

private:
    friend class Document;
    std::unique_ptr<LayoutNode> m_layout;
    friend class ParentNode;
    friend class Text;
    explicit Node(NodeType type) : m_type(type) {}

    NodeType m_type;
    ParentNode* m_parent = nullptr;
    Node* m_next = nullptr;
    Node* m_previous = nullptr;
};
