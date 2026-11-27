#include "tree/tree_builder.hpp"

bool TreeBuilder::buildFromList(const LinkedList& members_list, BinaryTree& tree) {
    if (members_list.isEmpty()) {
        return false;
    }

    bool inserted_any = false;
    do {
        inserted_any = false;
        const ListNode* current = members_list.getHead();

        while (current != nullptr) {
            const Member& member = current->getData();
            if (tree.findById(member.getId()) == nullptr) {
                if (tree.insertMember(member)) {
                    inserted_any = true;
                }
            }
            current = current->getNext();
        }
    } while (inserted_any);

    tree.updateSuccession();
    return tree.getRoot() != nullptr;
}