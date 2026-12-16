# Browsercraft LibHTML

A standalone C++17 adaptation of [SerenityOS's first LibHTML tree](https://github.com/SerenityOS/serenity/commit/a67e823838943b31fb7cea68bd592093e197cf16). The parser reads the input and preserves text whitespace.

## Build and run

```sh
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++
cmake --build build
ctest --test-dir build --output-on-failure
./build/tho "<p>Hello <b>world</b></p>"
```

Run `tho` alone to load the bundled `small.html` page, or use `./build/tho samples/lorem.html` to read a file. Arguments containing `<` are treated as inline markup. Pass `-` to read standard input, including plain text.

## Build with GNU Make

Run these commands from the project root or the `LibHTML` directory. On Windows, use `mingw32-make` with Ninja installed.

- `make` builds the static library and `tho` in `build/normal`.
- `make -f Makefile.host` builds the native `tho` program and its library dependency in `build/host`.
- Append `test` or `clean` to either command to run the tests or clean that build.

Both use the same CMake project. Run `./build/host/tho` from the project root to try the host build.

## Use the library

Link the CMake target `html`.

```cpp
#include <LibHTML/Parser/HTMLParser.h>
#include <LibHTML/Dump.h>
#include <LibHTML/Frame.h>

int main() {
    auto doc = parse_html("<h1>Hello</h1>");
    dump_tree(*doc);
    Frame frame;
    frame.set_document(doc.get());
    frame.layout();
    dump_tree(*doc->layout_node());
}
```

Parents own their children through unique pointers. Pass a fresh element or text node to `append_child` to extend the tree.

CMake embeds `LibHTML/CSS/Default.css` in the library. `tho` passes it to `parse_css()` and prints the rule count. The parser recognizes comma-separated lists of tag, ID and class selectors, including combinations such as `p.note`. It skips declaration bodies and unsupported selector lists. Styles are not yet applied to the document.

`tho` then prints the DOM and the layout tree before and after frame layout. The layout tree represents `html`, `body`, `h1` and `p` as blocks, `b` as inline, and text as leaves. Unsupported elements disconnect their subtrees from the layout root.

`Frame` borrows its document, so keep the document alive while attached. `layout()` builds the tree if needed and visits it recursively. The 800×600 frame currently sets only the document width. Child sizing and painting are still unimplemented.

Each DOM node owns its layout counterpart. Call `build_layout_tree()` again after editing the DOM. Rebuilding invalidates earlier layout pointers.

The parser supports nested tags, attributes, void elements and self-closing tags. It skips comments and declarations, ignores unmatched end tags and throws `std::length_error` above 256 open elements. It does not decode entities, handle script or style raw text, or implement HTML5 tree correction. Do not use it to sanitize HTML.
