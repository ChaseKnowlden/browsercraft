#pragma once
#include "Node.h"
#include <string>
#include <utility>

class Text final : public Node {
public:
    explicit Text(std::string data) : Node(NodeType::TEXT_NODE), m_data(std::move(data)) {}
    const std::string& data() const { return m_data; }

private:
    std::string m_data;
};
