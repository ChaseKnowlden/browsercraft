#pragma once
#include "ParentNode.h"
#include <string>
#include <utility>

struct Attribute {
    std::string name;
    std::string value;
};

class Element final : public ParentNode {
public:
    explicit Element(std::string name, std::vector<Attribute> attributes = {})
        : ParentNode(NodeType::ELEMENT_NODE)
        , m_name(std::move(name))
        , m_attributes(std::move(attributes))
    {
    }

    const std::string& tag_name() const { return m_name; }
    const std::vector<Attribute>& attributes() const { return m_attributes; }

private:
    std::string m_name;
    std::vector<Attribute> m_attributes;
};
