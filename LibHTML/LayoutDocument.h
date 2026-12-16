#pragma once
#include "LayoutNode.h"
#include "Document.h"

class LayoutDocument final : public LayoutNode {
public:
    explicit LayoutDocument(const Document& source) : LayoutNode(&source) {}
    const char* class_name() const override { return "LayoutDocument"; }
    const Document& node() const { return static_cast<const Document&>(*LayoutNode::node()); }
};
