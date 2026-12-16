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

## Use the library

Link the CMake target `html`.

```cpp
#include <LibHTML/Parser/Parser.h>
#include <LibHTML/Dump.h>

int main() {
    auto doc = parse("<h1>Hello</h1>");
    dump_tree(*doc);
    doc->build_layout_tree();
    dump_tree(*doc->layout_node());
}
```

Parents own their children through unique pointers. Pass a fresh element or text node to `append_child` to extend the tree.

`tho` prints the DOM followed by the layout tree. The layout tree represents `html`, `body`, `h1` and `p` as blocks, `b` as inline, and text as leaves. Unsupported elements disconnect their subtrees from the layout root. This stage does not calculate geometry or draw the page.

Each DOM node owns its layout counterpart. Call `build_layout_tree()` again after editing the DOM. Rebuilding invalidates earlier layout pointers.

The parser supports nested tags, attributes, void elements and self-closing tags. It skips comments and declarations, ignores unmatched end tags and throws `std::length_error` above 256 open elements. It does not decode entities, handle script or style raw text, or implement HTML5 tree correction. Do not use it to sanitize HTML.
