#include <LibHTML/CSS/StyleSheet.h>
#include <LibHTML/Dump.h>
#include <LibHTML/Frame.h>
#include <LibHTML/DOM/Element.h>
#include <LibHTML/Layout/LayoutText.h>
#include <LibHTML/Parser/HTMLParser.h>
#include <LibHTML/Parser/CSSParser.h>
#include <LibHTML/DOM/Text.h>
#include <sstream>

#define CHECK(condition) do { if (!(condition)) { std::cerr << #condition << '\n'; return 1; } } while (false)

int main()
{
    using Type = Selector::Component::Type;
    CHECK(StyleSheet::create({})->rules().empty());
    CHECK(Selector::Component {}.type == Type::Invalid);
    struct InheritedValue final : StyleValue {
        InheritedValue() : StyleValue(Inherit) {}
    };
    auto inherited = std::make_shared<InheritedValue>();
    Selector note({ { Type::TagName, "p" }, { Type::Class, "note" } });
    Selector intro({ { Type::Id, "intro" } });
    auto color = StyleDeclaration::create("color", inherited);
    auto first = StyleRule::create({ note, intro }, { color, StyleDeclaration::create("font-size", inherited) });
    auto sheet = StyleSheet::create({ first, StyleRule::create({ intro }, { color }) });
    CHECK(sheet->rules().front() == first);
    first.reset();
    color.reset();
    inherited.reset();
    CHECK(sheet->rules().size() == 2);
    std::ostringstream sheet_dump;
    dump_sheet(*sheet, sheet_dump);
    CHECK(sheet_dump.str().find("}: 2 rule(s)\n") != std::string::npos);
    CHECK(std::string_view(default_stylesheet_source).find("font-family: Katica;") != std::string_view::npos);
    auto defaults = parse_css(default_stylesheet_source);
    CHECK(defaults && defaults->rules().size() == 8);
    CHECK(defaults->rules()[1]->selectors().size() == 6);
    CHECK(defaults->rules()[1]->selectors()[5].components().at(0).value == "title");
    CHECK(defaults->rules().back()->selectors().at(0).components().at(0).value == "p");
    CHECK(parse_css("")->rules().empty());
    auto parsed = parse_css(" p.note-1, #intro_2 , .box { content: '}'; /* } */ } b{}");
    CHECK(parsed->rules().size() == 2);
    CHECK(parsed->rules()[0]->declarations().size() == 1);
    CHECK(parsed->rules()[1]->declarations().empty());
    const auto& content = *parsed->rules()[0]->declarations()[0];
    CHECK(content.property_name() == "content");
    CHECK(dynamic_cast<const PrimitiveStyleValue&>(content.value()).to_string() == "'}'");
    const auto& html_declarations = defaults->rules()[0]->declarations();
    CHECK(html_declarations.size() == 2);
    CHECK(html_declarations[0]->property_name() == "display");
    CHECK(html_declarations[1]->property_name() == "font-family");
    CHECK(html_declarations[1]->value().type() == StyleValue::Primitive);
    CHECK(dynamic_cast<const PrimitiveStyleValue&>(html_declarations[1]->value()).to_string() == "Katica");
    auto mixed_css = parse_css(std::string("a{ broken; empty: ; /* ; */ content : 'a;b'; margin: 1px 2px }"));
    const auto& properties = mixed_css->rules().at(0)->declarations();
    CHECK(properties.size() == 2);
    CHECK(dynamic_cast<const PrimitiveStyleValue&>(properties[0]->value()).to_string() == "'a;b'");
    CHECK(dynamic_cast<const PrimitiveStyleValue&>(properties[1]->value()).to_string() == "1px 2px");
    const auto& selectors = parsed->rules()[0]->selectors();
    CHECK(selectors.size() == 3);
    CHECK(selectors[0].components().at(0).type == Type::TagName);
    CHECK(selectors[0].components().at(1).type == Type::Class);
    CHECK(selectors[0].components()[1].value == "note-1");
    CHECK(selectors[1].components().at(0).type == Type::Id);
    CHECK(selectors[1].components()[0].value == "intro_2");
    CHECK(selectors[2].components().at(0).value == "box");
    CHECK(parse_css(".,#{} p, {} valid{} h1{")->rules().size() == 1);
    CHECK(parse_css("/* { */ p{} /* unfinished")->rules().size() == 1);
    const auto& rule = *sheet->rules().front();
    CHECK(rule.selectors().size() == 2);
    CHECK(rule.selectors()[0].components().at(0).value == "p");
    CHECK(rule.selectors()[0].components().at(1).type == Type::Class);
    CHECK(rule.selectors()[1].components().at(0).value == "intro");
    CHECK(rule.declarations().size() == 2);
    CHECK(rule.declarations()[0] == sheet->rules()[1]->declarations().at(0));
    CHECK(rule.declarations()[0]->property_name() == "color");
    CHECK(rule.declarations()[0]->value().type() == StyleValue::Inherit);
    CHECK(&rule.declarations()[0]->value() == &rule.declarations()[1]->value());
    auto rejects_null = [](auto create) {
        try {
            create();
            return false;
        } catch (const std::invalid_argument&) {
            return true;
        }
    };
    CHECK(rejects_null([] { StyleDeclaration::create("color", nullptr); }));
    CHECK(rejects_null([] { StyleRule::create({}, { nullptr }); }));
    CHECK(rejects_null([] { StyleSheet::create({ nullptr }); }));

    auto empty = parse_html("");
    CHECK(empty->is_document() && !empty->first_child() && !empty->last_child());

    auto framed = parse_html("<p>Frame test</p>");
    Frame frame;
    frame.layout();
    CHECK(!frame.document());
    frame.set_document(framed.get());
    frame.layout();
    const Frame& view = frame;
    const auto* frame_root = view.document()->layout_node();
    CHECK(frame_root && frame_root->style().size().width() == 800);
    CHECK(frame_root->rect().width() == 800 && frame_root->rect().height() == 0);
    CHECK(frame_root->first_child() && frame_root->first_child()->rect().width() == 0);
    CHECK(frame_root->has_children() && !frame_root->parent_layout_node());
    const auto* paragraph_box = frame_root->first_child();
    CHECK(paragraph_box->parent_layout_node() == frame_root && paragraph_box->has_children());
    const auto* leaf = paragraph_box->first_child();
    CHECK(leaf && leaf->is_text() && !leaf->has_children());
    CHECK(leaf->parent_layout_node() == paragraph_box);
    CHECK(static_cast<const LayoutText&>(*leaf).runs().empty());
    LayoutText::Run run { { 3, 7 }, "Frame test" };
    CHECK(run.pos.x() == 3 && run.pos.y() == 7 && run.text == "Frame test");
    framed->layout_node()->set_rect({ 1, 2, 3, 4 });
    frame.layout();
    CHECK(framed->layout_node() == frame_root);
    CHECK(frame_root->rect().width() == 800 && frame_root->rect().height() == 4);
    CHECK(frame_root->rect().x() == 1 && frame_root->rect().y() == 2);
    frame.set_document(nullptr);
    frame.layout();
    CHECK(!view.document());

    auto doc = parse_html("<!doctype html><!-- hidden --><P id=abc title='a>b' hidden>Hello<br>there</p><hr/>");
    auto* p = doc->first_child();
    CHECK(p && p->is_element() && p->parent() == doc.get());
    CHECK(!p->previous_sibling() && p->next_sibling() == doc->last_child());
    CHECK(doc->last_child()->previous_sibling() == p && !doc->last_child()->next_sibling());
    auto& element = static_cast<Element&>(*p);
    CHECK(element.attributes().size() == 3);
    CHECK(element.first_child()->is_text());
    CHECK(static_cast<Text*>(element.first_child())->data() == "Hello");
    std::ostringstream out;
    dump_tree(*doc, out);
    CHECK(out.str() == "*Document*\n  <p id=abc title=a>b hidden=>\n"
                       "    \"Hello\"\n    <br>\n    \"there\"\n  <hr>\n");

    auto page_with_attributes = parse_html("<body\nbgcolor=\"#408080\" text='#ffffff' data-x_2 = ok disabled><p></p></body>");
    auto& body = static_cast<Element&>(*page_with_attributes->first_child());
    CHECK(body.attribute("bgcolor") == "#408080");
    CHECK(body.attribute("text") == "#ffffff");
    CHECK(body.attribute("data-x_2") == "ok");
    CHECK(body.attribute("missing").empty());
    CHECK(body.attributes().size() == 4);
    CHECK(static_cast<Element*>(body.first_child())->attributes().empty());
    body.set_attribute("text", "black");
    body.set_attribute("id", "main");
    std::string collected;
    body.for_each_attribute([&](const auto& name, const auto& value) {
        collected += name + "=" + value + ";";
    });
    CHECK(collected == "bgcolor=#408080;text=black;data-x_2=ok;disabled=;id=main;");
    body.set_attributes({ { "class", "new" } });
    CHECK(body.attributes().size() == 1 && body.attribute("class") == "new");

    auto broken = parse_html("<div><b>x</unknown></div>1 < 2<!--");
    CHECK(broken->last_child()->is_text());
    CHECK(static_cast<Text*>(broken->last_child())->data() == "1 < 2");
    CHECK(parse_html("<a href=\"unfinished")->first_child()->is_element());

    auto mixed = parse_html("<p>This is a <b>very small</b> test page :^)</p>");
    auto& paragraph = static_cast<Element&>(*mixed->first_child());
    auto* bold = paragraph.first_child()->next_sibling();
    CHECK(bold && bold->is_element() && bold->next_sibling() == paragraph.last_child());
    CHECK(static_cast<Text*>(paragraph.first_child())->data() == "This is a ");
    CHECK(static_cast<Text*>(paragraph.last_child())->data() == " test page :^)");

    for (auto tag : { "area", "base", "br", "col", "embed", "hr", "img",
                      "input", "link", "meta", "param", "source", "track", "wbr" }) {
        auto page = parse_html(std::string("<body><") + tag + ">after</body>");
        auto& body = static_cast<Element&>(*page->first_child());
        CHECK(body.first_child()->is_element());
        CHECK(body.first_child()->next_sibling() == body.last_child());
        CHECK(body.last_child()->is_text());
    }

    CHECK(!mixed->layout_node());
    mixed->build_layout_tree();
    auto* root = mixed->layout_node();
    CHECK(root && root->node() == mixed.get());
    CHECK(std::string_view(root->class_name()) == "LayoutDocument");
    auto* block = root->first_child();
    CHECK(block && block == paragraph.layout_node() && block == root->last_child());
    CHECK(std::string_view(block->class_name()) == "LayoutBlock");
    auto* inline_box = bold->layout_node();
    CHECK(inline_box && inline_box->parent_node() == block);
    CHECK(std::string_view(inline_box->class_name()) == "LayoutInline");
    CHECK(inline_box->previous_sibling() == block->first_child());
    CHECK(inline_box->next_sibling() == block->last_child());
    CHECK(inline_box->first_child()->is_text());
    CHECK(!block->is_anonymous());
    const LayoutNode& styled = *block;
    CHECK(styled.style().font_style() == FontStyle::Normal);
    CHECK(styled.style().text_color().value() == 0);
    CHECK(styled.style().background_color().value() == 0);
    for (const Box* box : { &styled.style().offset(), &styled.style().margin(), &styled.style().padding() })
        CHECK(box->top == 0 && box->right == 0 && box->bottom == 0 && box->left == 0);
    block->style().offset().left = -5;
    block->style().margin().top = 12;
    block->style().padding().right = 8;
    CHECK(styled.style().offset().left == -5);
    CHECK(styled.style().margin().top == 12);
    CHECK(styled.style().padding().right == 8);
    CHECK(inline_box->style().margin().top == 0);

    block->set_rect({ -3, 7, 120, 24 });
    std::ostringstream layout_dump;
    dump_tree(*root, layout_dump);
    CHECK(layout_dump.str() ==
        "LayoutDocument {#document} at (0,0) size 0x0\n"
        "  LayoutBlock {p} at (-3,7) size 120x24\n"
        "    LayoutText {#text} at (0,0) size 0x0 \"This is a \"\n"
        "    LayoutInline {b} at (0,0) size 0x0\n"
        "      LayoutText {#text} at (0,0) size 0x0 \"very small\"\n"
        "    LayoutText {#text} at (0,0) size 0x0 \" test page :^)\"\n");

    struct AnonymousNode final : LayoutNode {
        AnonymousNode() : LayoutNode(nullptr) {}
    } anonymous;
    CHECK(anonymous.is_anonymous());
    std::ostringstream anonymous_dump;
    dump_tree(anonymous, anonymous_dump);
    CHECK(anonymous_dump.str() == "LayoutNode {(anonymous)} at (0,0) size 0x0\n");

    auto& heading = mixed->append_child(std::make_unique<Element>("h1"));
    mixed->build_layout_tree();
    CHECK(mixed->layout_node()->first_child() == paragraph.layout_node());
    CHECK(paragraph.layout_node()->next_sibling() == heading.layout_node());
    CHECK(heading.layout_node() && !heading.layout_node()->next_sibling());

    auto full = parse_html("<html><head><title>Hidden</title></head><body>Visible</body></html>");
    full->build_layout_tree();
    auto& html = static_cast<Element&>(*full->first_child());
    CHECK(!html.first_child()->layout_node());
    CHECK(html.layout_node()->first_child() == html.last_child()->layout_node());
    std::ostringstream visible;
    dump_tree(*full->layout_node(), visible);
    CHECK(visible.str().find("Hidden") == std::string::npos);
    CHECK(visible.str().find("Visible") != std::string::npos);

    Text whitespace(" \t\n\r\f\v");
    LayoutText spacing(whitespace);
    CHECK(spacing.text() == " ");
    CHECK(whitespace.data() == " \t\n\r\f\v");
    std::ostringstream spacing_dump;
    dump_tree(spacing, spacing_dump);
    CHECK(spacing_dump.str() == "LayoutText {#text} at (0,0) size 0x0 \" \"\n");
    Text words("\t hello  world \n");
    CHECK(LayoutText(words).text() == words.data());
    Text empty_text("");
    CHECK(LayoutText(empty_text).text() == " ");

    std::string deep;
    for (int i = 0; i < 257; ++i)
        deep += "<b>";
    try {
        parse_html(deep);
        CHECK(false);
    } catch (const std::length_error&) {
    }
}
