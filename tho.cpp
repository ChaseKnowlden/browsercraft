#include <LibHTML/Dump.h>
#include <LibHTML/Frame.h>
#include <LibHTML/Parser/CSSParser.h>
#include <LibHTML/Parser/HTMLParser.h>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

static void show_trees(std::string_view html)
{
    auto sheet = parse_css(default_stylesheet_source);
    dump_sheet(*sheet);

    auto doc = parse_html(html);
    dump_tree(*doc);
    doc->build_layout_tree();
    std::cout << "\033[33;1mLayout tree before layout:\033[0m\n";
    dump_tree(*doc->layout_node());

    Frame frame;
    frame.set_document(doc.get());
    frame.layout();
    std::cout << "\033[33;1mLayout tree after layout:\033[0m\n";
    dump_tree(*doc->layout_node());
}

int main(int argc, char** argv)
{
    if (argc > 2) {
        std::cerr << "Usage: tho [FILE|HTML|-]\n";
        return 2;
    }
    try {
        std::string_view arg = argc == 2 ? argv[1] : "";
        if (arg.find('<') != arg.npos) {
            show_trees(arg);
            return 0;
        }

        std::ifstream file;
        if (arg != "-") {
            auto path = argc == 1
                ? std::filesystem::path(argv[0]).parent_path() / "samples" / "small.html"
                : std::filesystem::path(arg);
            file.open(path, std::ios::binary);
            if (!file) {
                std::cerr << "Error: cannot open " << path << '\n';
                return 1;
            }
        }
        std::istream& input = file.is_open() ? file : std::cin;
        std::ostringstream html;
        if (input.peek() != std::istream::traits_type::eof())
            html << input.rdbuf();
        if (input.bad() || !html) {
            std::cerr << "Error: cannot read input\n";
            return 1;
        }
        show_trees(html.str());
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
