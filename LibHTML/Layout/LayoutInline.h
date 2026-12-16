#pragma once
#include <LibHTML/Layout/LayoutNode.h>
#include <LibHTML/DOM/Element.h>

class LayoutInline final : public LayoutNode {
public:
    explicit LayoutInline(const Element& source) : LayoutNode(&source) {}
    const char* class_name() const override { return "LayoutInline"; }
};
