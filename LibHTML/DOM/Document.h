#pragma once
#include <LibHTML/DOM/ParentNode.h>

class Document final : public ParentNode {
public:
    Document() : ParentNode(NodeType::DOCUMENT_NODE) {}
    std::unique_ptr<LayoutNode> create_layout_node() override;
    void build_layout_tree();

private:
    static void build_layout_subtree(Node&, LayoutNode*);
};
