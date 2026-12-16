#pragma once
#include <LibHTML/Layout/LayoutNode.h>
#include <LibHTML/Layout/Point.h>
#include <LibHTML/DOM/Text.h>
#include <vector>

class LayoutText final : public LayoutNode {
public:
    explicit LayoutText(const Text& source) : LayoutNode(&source) {}
    const char* class_name() const override { return "LayoutText"; }
    const Text& node() const { return static_cast<const Text&>(*LayoutNode::node()); }
    const std::string& text() const;
    bool is_text() const override { return true; }
    void layout() override;

    struct Run {
        Point pos;
        std::string text;
    };

    const std::vector<Run>& runs() const { return m_runs; }

private:
    void compute_runs();
    std::vector<Run> m_runs;
};
