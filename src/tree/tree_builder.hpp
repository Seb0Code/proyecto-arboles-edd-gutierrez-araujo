#pragma once

#include "structures/linked_list.hpp"
#include "tree/binary_tree.hpp"

class TreeBuilder {
public:
    static bool buildFromList(const LinkedList& members_list, BinaryTree& tree);
};