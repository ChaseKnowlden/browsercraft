#pragma once
#include "LayoutNode.h"
#include "Text.h"

class LayoutText final : public LayoutNode {
public:
    explicit LayoutText(const Text& source) : LayoutNode(&source) {}
    const char* class_name() const override { return "LayoutText"; }
    const Text& node() const { return static_cast<const Text&>(*LayoutNode::node()); }
    const std::string& text() const;
    bool is_text() const override { return true; }
};
