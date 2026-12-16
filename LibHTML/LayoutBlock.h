#pragma once
#include "LayoutNode.h"
#include "Element.h"

class LayoutBlock final : public LayoutNode {
public:
    explicit LayoutBlock(const Element& source) : LayoutNode(&source) {}
    const char* class_name() const override { return "LayoutBlock"; }
};
