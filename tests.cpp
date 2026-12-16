#include <LibHTML/Dump.h>
#include <LibHTML/Element.h>
#include <LibHTML/Parser.h>
#include <LibHTML/Text.h>
#include <sstream>

#define CHECK(condition) do { if (!(condition)) { std::cerr << #condition << '\n'; return 1; } } while (false)

int main()
{
    auto empty = parse("");
    CHECK(empty->is_document() && !empty->first_child() && !empty->last_child());

    auto doc = parse("<!doctype html><!-- hidden --><P id=abc title='a>b' hidden>Hello<br>there</p><hr/>");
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
    CHECK(out.str() == "*Document*\n   <p id=\"abc\" title=\"a>b\" hidden=\"\">\n"
                       "      \"Hello\"\n      <br>\n      \"there\"\n   <hr>\n");

    auto broken = parse("<div><b>x</unknown></div>1 < 2<!--");
    CHECK(broken->last_child()->is_text());
    CHECK(static_cast<Text*>(broken->last_child())->data() == "1 < 2");
    CHECK(parse("<a href=\"unfinished")->first_child()->is_element());

    auto mixed = parse("<p>This is a <b>very small</b> test page :^)</p>");
    auto& paragraph = static_cast<Element&>(*mixed->first_child());
    auto* bold = paragraph.first_child()->next_sibling();
    CHECK(bold && bold->is_element() && bold->next_sibling() == paragraph.last_child());
    CHECK(static_cast<Text*>(paragraph.first_child())->data() == "This is a ");
    CHECK(static_cast<Text*>(paragraph.last_child())->data() == " test page :^)");

    for (auto tag : { "area", "base", "br", "col", "embed", "hr", "img",
                      "input", "link", "meta", "param", "source", "track", "wbr" }) {
        auto page = parse(std::string("<body><") + tag + ">after</body>");
        auto& body = static_cast<Element&>(*page->first_child());
        CHECK(body.first_child()->is_element());
        CHECK(body.first_child()->next_sibling() == body.last_child());
        CHECK(body.last_child()->is_text());
    }

    std::string deep;
    for (int i = 0; i < 257; ++i)
        deep += "<b>";
    try {
        parse(deep);
        CHECK(false);
    } catch (const std::length_error&) {
    }
}
