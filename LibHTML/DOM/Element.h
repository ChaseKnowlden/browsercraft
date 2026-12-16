#pragma once
#include <LibHTML/DOM/ParentNode.h>
#include <string>
#include <string_view>
#include <utility>

class Attribute {
public:
    Attribute(std::string name, std::string value)
        : m_name(std::move(name))
        , m_value(std::move(value))
    {
    }

    const std::string& name() const { return m_name; }
    const std::string& value() const { return m_value; }
    void set_value(std::string value) { m_value = std::move(value); }

private:
    std::string m_name;
    std::string m_value;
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
    std::unique_ptr<LayoutNode> create_layout_node() override;
    const std::vector<Attribute>& attributes() const { return m_attributes; }

    std::string attribute(std::string_view name) const
    {
        for (const auto& attr : m_attributes)
            if (attr.name() == name)
                return attr.value();
        return {};
    }

    void set_attribute(std::string name, std::string value)
    {
        for (auto& attr : m_attributes) {
            if (attr.name() == name) {
                attr.set_value(std::move(value));
                return;
            }
        }
        m_attributes.emplace_back(std::move(name), std::move(value));
    }

    void set_attributes(std::vector<Attribute> attributes)
    {
        m_attributes = std::move(attributes);
    }

    template<class Callback>
    void for_each_attribute(Callback callback) const
    {
        for (const auto& attr : m_attributes)
            callback(attr.name(), attr.value());
    }

private:
    std::string m_name;
    std::vector<Attribute> m_attributes;
};
