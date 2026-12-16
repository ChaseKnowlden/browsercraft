#pragma once
#include <iostream>

class Node;
class LayoutNode;
void dump_tree(const LayoutNode&, std::ostream& = std::cout);
void dump_tree(const Node&, std::ostream& = std::cout);
