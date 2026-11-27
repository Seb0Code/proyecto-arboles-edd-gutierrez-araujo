#include "binary_tree.hpp"

//Constructor
BinaryTree::BinaryTree() {
    this->root = nullptr;
    this->currentBoss = nullptr;
}

//Destructor
BinaryTree::~BinaryTree() {
    destroyTree(this->root);
}

//Funcion destruir arbol
void BinaryTree::destroyTree(Node* current) {
    if (current == nullptr) {
        return;
    }
    destroyTree(current->left);
    destroyTree(current->right);
    delete current;
}

//Getters
Node* BinaryTree::getRoot() const {
    return this->root;
}

Node* BinaryTree::getCurrentBoss() const {
    return this->currentBoss;
}

//Funcion para obtener id
Node* BinaryTree::findById(int id) const {
    return findByIdRecursive(this->root, id);
}

//Funcion utilizada en obtener id
Node* BinaryTree::findByIdRecursive(Node* current, int id) const {
    if (current == nullptr) {
        return nullptr;
    }
    if (current->member.getId() == id) {
        return current;
    }

    Node* found_left = findByIdRecursive(current->left, id);
    if (found_left != nullptr) {
        return found_left;
    }

    return findByIdRecursive(current->right, id);
}

//Funcion para insertar miembro al arbol binario
bool BinaryTree::insertMember(const Member& member) {
    //Evitar insertar IDs duplicados
    if (findById(member.getId()) != nullptr) {
        return false;
    }

    Node* new_node = new Node(member);

    //Si el arbol esta vacio, este miembro es la raiz
    if (this->root == nullptr) {
        this->root = new_node;
        if (member.isBoss()) {
            this->currentBoss = new_node;
        }
        return true;
    }

    //Buscar al jefe directo usando id_boss
    Node* boss_node = findById(member.getIdBoss());
    if (boss_node == nullptr) {
        delete new_node;
        return false;
    }

    //Conectar en izquierda o derecha
    if (boss_node->left == nullptr) {
        boss_node->left = new_node;
        new_node->parent = boss_node;
    } else if (boss_node->right == nullptr) {
        boss_node->right = new_node;
        new_node->parent = boss_node;
    } else {
        delete new_node;
        return false;
    }

    if (member.isBoss()) {
        this->currentBoss = new_node;
    }

    return true;
}

//Recorrido en Preorden mostrando solo miembros vivos
void BinaryTree::traverseSuccession(void (*visit)(const Member&)) const {
    if (visit == nullptr) {
        return;
    }
    traverseAliveRecursive(this->root, visit);
}

void BinaryTree::traverseAliveRecursive(Node* current, void (*visit)(const Member&)) const {
    if (current == nullptr) {
        return;
    }

    if (!current->member.isDead()) {
        visit(current->member);
    }

    traverseAliveRecursive(current->left, visit);
    traverseAliveRecursive(current->right, visit);
}

//Verifica si un nodo es elegible como jefe libre (vivo, libre y edad <= 70)
bool BinaryTree::isEligibleFree(Node* node) const {
    if (node == nullptr) {
        return false;
    }
    return !node->member.isDead() &&
           !node->member.inJail() &&
           node->member.getAge() <= 70;
}

//Busca el primer sucesor elegible en un subarbol (libre o en carcel segun allow_jail)
Node* BinaryTree::findFirstEligibleInSubtree(Node* current, bool allow_jail) const {
    if (current == nullptr) {
        return nullptr;
    }

    if (!allow_jail) {
        if (isEligibleFree(current)) {
            return current;
        }
    } else {
        if (!current->member.isDead() && current->member.inJail()) {
            return current;
        }
    }

    Node* found_left = findFirstEligibleInSubtree(current->left, allow_jail);
    if (found_left != nullptr) {
        return found_left;
    }

    return findFirstEligibleInSubtree(current->right, allow_jail);
}

//Busca el primer nodo con dos sucesores libres y devuelve su primer sucesor elegible
Node* BinaryTree::findNodeWithTwoFreeSuccessors(Node* current) const {
    if (current == nullptr) {
        return nullptr;
    }

    bool left_free = (current->left != nullptr && !current->left->member.isDead() && !current->left->member.inJail());
    bool right_free = (current->right != nullptr && !current->right->member.isDead() && !current->right->member.inJail());

    if (left_free && right_free) {
        Node* candidate = findFirstEligibleInSubtree(current->left, false);
        if (candidate != nullptr) {
            return candidate;
        }
        candidate = findFirstEligibleInSubtree(current->right, false);
        if (candidate != nullptr) {
            return candidate;
        }
    }

    Node* found_left = findNodeWithTwoFreeSuccessors(current->left);
    if (found_left != nullptr) {
        return found_left;
    }

    return findNodeWithTwoFreeSuccessors(current->right);
}