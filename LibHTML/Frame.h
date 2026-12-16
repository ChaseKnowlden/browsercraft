#pragma once
#include <LibHTML/DOM/Document.h>
#include <LibHTML/Layout/Size.h>

class Frame {
public:
    Document* document() { return m_document; }
    const Document* document() const { return m_document; }
    // The caller owns the document and must keep it alive while attached.
    void set_document(Document* document) { m_document = document; }
    void layout();

private:
    Document* m_document = nullptr;
    Size m_size { 800, 600 };
};
