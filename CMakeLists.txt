cmake_minimum_required(VERSION 3.16)
project(Browsercraft LANGUAGES CXX)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS LibHTML/CSS/Default.css)
file(READ LibHTML/CSS/Default.css DEFAULT_CSS)
configure_file(LibHTML/CSS/DefaultStyleSheetSource.cpp.in DefaultStyleSheetSource.cpp @ONLY)

add_library(html STATIC
    ${CMAKE_CURRENT_BINARY_DIR}/DefaultStyleSheetSource.cpp
    LibHTML/Parser/CSSParser.cpp
    LibHTML/Parser/HTMLParser.cpp
    LibHTML/Dump.cpp
    LibHTML/Frame.cpp
    LibHTML/Layout/Layout.cpp
)
target_include_directories(html PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(html PUBLIC cxx_std_17)

add_executable(tho tho.cpp)
target_link_libraries(tho PRIVATE html)
foreach(page small lorem)
    configure_file(samples/${page}.html samples/${page}.html COPYONLY)
endforeach()
set_target_properties(tho PROPERTIES RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_CURRENT_BINARY_DIR}>")

include(CTest)
if(BUILD_TESTING)
    add_executable(html_tests tests.cpp)
    target_link_libraries(html_tests PRIVATE html)
    add_test(NAME html_tests COMMAND html_tests)
    add_test(NAME default_page COMMAND tho)
    set_tests_properties(default_page PROPERTIES PASS_REGULAR_EXPRESSION "very small")
    add_test(NAME file_input COMMAND tho samples/lorem.html)
    set_tests_properties(file_input PROPERTIES PASS_REGULAR_EXPRESSION "Lorem Ipsum")
    add_test(NAME missing_file COMMAND tho nonexistent.html)
    set_tests_properties(missing_file PROPERTIES WILL_FAIL TRUE)
endif()

install(TARGETS html tho)
install(DIRECTORY samples DESTINATION bin)
install(DIRECTORY LibHTML DESTINATION include FILES_MATCHING PATTERN "*.h")
