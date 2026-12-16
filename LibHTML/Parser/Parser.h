#pragma once
#include <LibHTML/DOM/Document.h>
#include <string_view>

std::unique_ptr<Document> parse(std::string_view html);
