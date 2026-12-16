#include <LibHTML/Frame.h>

void Frame::layout()
{
    if (!m_document)
        return;

    if (!m_document->layout_node())
        m_document->build_layout_tree();

    auto& root = *m_document->layout_node();
    root.style().size().set_width(m_size.width());
    root.layout();
}
