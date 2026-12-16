#pragma once
#include "ParentNode.h"

class Document final : public ParentNode {
public:
    Document() : ParentNode(NodeType::DOCUMENT_NODE) {}
};
